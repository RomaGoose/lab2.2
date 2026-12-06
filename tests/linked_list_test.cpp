#include "catch2/catch_test_macros.hpp"
#include "linked_list.hpp"

#include <stdexcept>
#include <vector>

template<class T>
static T* to_array(const linked_list<T>& list){
    size_t size = list.size();
    auto arr = new T[size];
    auto it = list.begin();
    for(size_t i = 0; it!=list.end(); ++i, ++it){
        arr[i] = *it;
    }
    return arr;
}
template<class T>
static bool operator==(linked_list<T>& list, std::initializer_list<T> arr){
    if(arr.size() != list.size()) return false;
    return std::equal(std::begin(arr), std::end(arr), list.begin());
}
template<class T>
static std::ostream& operator<<(std::ostream& os, const linked_list<T>& list){
            os << "list: {";
            for(auto el: list){
                os << el << ", ";
            }
            return os << "}\n";
        }


TEST_CASE("linked_list constructor", "[linked_list]"){
    int arr[]={1233,124,412, 123, 34531};
    
    SECTION("default constructor"){
        linked_list<int> list;

        CHECK(list.size() == 0);
    }

    SECTION("full constructor"){
        linked_list<int> list(arr, 5);
        size_t size = list.size();
        
        REQUIRE(size == 5);

        int* check_arr = to_array(list);
        CHECK(std::equal(check_arr, check_arr + size, arr));
        delete[] check_arr;
    }
    SECTION("full constructor (empty case)"){
        linked_list<int> list(arr, 0);
        size_t size = list.size();
        
        REQUIRE(size == 0);

        int* check_arr = to_array(list);
        CHECK(std::equal(check_arr, check_arr + size, arr));
        delete[] check_arr;
    }

    SECTION("copy constructor"){
        linked_list<int> list(arr, 5);
        linked_list<int> copy_list(list);
        size_t size = copy_list.size();

        list.insert_at(2, 5);
        list.at(3) = 123;
        int new_arr[] = {arr[0], arr[1], 5, 123, arr[3], arr[4]};
        
        REQUIRE(size == 5);
        REQUIRE(list.size() == 6);

        int* check_arr = to_array(copy_list);
        int* arr_copied_from = to_array(list);
        CHECK(std::equal(check_arr, check_arr + size, arr));
        CHECK(std::equal(new_arr, new_arr + size + 1, arr_copied_from));
        delete[] check_arr;
        delete[] arr_copied_from;
    }

    SECTION("copy constructor empty"){
        linked_list<int> list;
        linked_list<int> empty_copy(list);

        CHECK(empty_copy.size() == 0);
    }

    SECTION("intializer list"){
        int arr[] = {1,2,3,4,5};
        linked_list<int> list(arr, 5);

        REQUIRE(list.size()==5);

        CHECK(operator==(list, {1,2,3,4,5}));
    }
}

TEST_CASE("linked_list opertor=", "[linked_list]"){

    float arr[] = {1.123,2.4214,3.412};
    linked_list<float> list(arr, 3);
        
    SECTION("copy assignment"){
        linked_list<float> list_copy;
        list_copy = list;

        list.prepend(3.14);
        list.insert_at(3, 0.69);

        REQUIRE(list_copy.size() == 3);
        REQUIRE(list.size() == 5);

        float* arr_copy = to_array(list_copy);
        float* arr_copied_from = to_array(list);
        float new_arr[] = {3.14, arr[0], arr[1], 0.69, arr[2]};


        CHECK(std::equal(std::begin(arr), std::end(arr), arr_copy));
        CHECK(std::equal(std::begin(new_arr), std::end(new_arr), arr_copied_from));
        delete[] arr_copy;
        delete[] arr_copied_from;
    }

    SECTION("self-assignment"){
        list = list;

        REQUIRE(list.size() == 3);        

        float* arr_self = to_array(list);

        CHECK(std::equal(std::begin(arr), std::end(arr), arr_self));
        delete[] arr_self;
    }
}

TEST_CASE("linked_list isnert", "[linked_list]"){
    int arr[] = {1,2,3,4};
    linked_list<int> list(arr, 4);

    SECTION("first"){
        list.insert_at(0, 0);

        int new_arr[] = {0,1,2,3,4};
        int* list_arr = to_array(list);

        CHECK(std::equal(std::begin(new_arr), std::end(new_arr), list_arr));

        delete[] list_arr;
    }
    SECTION("last"){
        list.insert_at(4, 5);

        int new_arr[] = {1,2,3,4,5};
        int* list_arr = to_array(list);

        CHECK(std::equal(std::begin(new_arr), std::end(new_arr), list_arr));

        delete[] list_arr;
    }
    SECTION("insert middle"){
        list.insert_at(2, 23);

        int new_arr[] = {1,2,23,3,4};
        int* list_arr = to_array(list);

        CHECK(std::equal(std::begin(new_arr), std::end(new_arr), list_arr));

        delete[] list_arr;
    }
}

TEST_CASE("linked_list concat operators", "[linked_list]"){
    int arr1[] = {1,2,3};
    int arr2[] = {4,5};
    int arr_expect[] = {1,2,3,4,5};

    linked_list<int> list1(arr1, 3);
    linked_list<int> list2(arr2, 2);

    SECTION("operator+"){
        SECTION("with empty"){
            linked_list<int> empty;
            linked_list<int> list_concat1 = empty + list1;
            linked_list<int> list_concat2 = list1 + empty;

            REQUIRE(list_concat1.size() == list1.size());
            REQUIRE(list_concat2.size() == list1.size());
 
            int* arr_1 = to_array(list_concat1);
            int* arr_2 = to_array(list_concat2);

            CHECK(operator==(list_concat1, {1,2,3}));
            CHECK(std::equal(arr1, arr1 + 3, arr_1));
            CHECK(std::equal(arr1, arr1 + 3, arr_2));
            

            delete[] arr_1;
            delete[] arr_2;
        }
        linked_list<int> list_concat = list1 + list2;

        REQUIRE(list_concat.size() == list1.size() + list2.size());

        int* arr_concat = to_array(list_concat);

        CHECK(std::equal(arr_expect, arr_expect + 5, arr_concat));
        delete[] arr_concat;
    }

    SECTION("chaining operator+"){
        int arr3[] = {6,7,8};
        int arr_expect[] = {1,2,3,4,5,6,7,8};

        
        linked_list<int> list3(arr3, 3);
        linked_list<int> list_concat = list1 + list2 + list3;

        REQUIRE(list_concat.size() == list1.size() + list2.size() + list3.size());

        int* arr_concat = to_array(list_concat);

        CHECK(std::equal(arr_expect, arr_expect + 5, arr_concat));
        delete[] arr_concat;
    }

    SECTION("operator+="){
        size_t old_size = list1.size();
        list1 += list2;

        REQUIRE(list1.size() == old_size + list2.size());

        int* arr_concat = to_array(list1);

        CHECK(std::equal(arr_expect, arr_expect + 5, arr_concat));
        delete[] arr_concat;
    }
}

TEST_CASE("linked_list access exceptions", "[linked_list]"){
    int arr[] = {1,2,3};
    linked_list<int> list(arr, 3);
    linked_list<int> empty;
    const auto& cref = list;
    const auto& cref_empty = empty;

    
    SECTION("at out_of_range"){
        CHECK_THROWS(list.at(3));
        CHECK_THROWS(list.at(-1));
    }
    SECTION("first out_of_range"){
        CHECK_THROWS(empty.first());
    }
    SECTION("last out_of_range"){
        CHECK_THROWS(empty.first());
    }

    SECTION("const access"){
        SECTION("cosnt at out_of_range"){
            CHECK_THROWS(cref.at(3));
            CHECK_THROWS(cref.at(-1));
        }
        SECTION("const first out_of_range"){
            CHECK_THROWS(cref_empty.first());
        }
        SECTION("const last out_of_range"){
            CHECK_THROWS(cref_empty.last());
        }
    }


    SECTION("insert_at out_of_range"){
        CHECK_THROWS(list.insert_at(4, 3));
        CHECK_THROWS(list.insert_at(-1, 3));
        CHECK_NOTHROW(list.insert_at(3, 3));
    }

    SECTION("get_sublist"){
        CHECK_THROWS(list.get_sublist(3, 0));
        CHECK_THROWS(list.get_sublist(-1, 0));
        CHECK_THROWS(list.get_sublist(0, 4));
        CHECK_THROWS(list.get_sublist(0, -1));
        CHECK_NOTHROW(list.get_sublist(0, 3));
    }
}

TEST_CASE("linked_list adding an element", "[linked_list]"){
    int arr[] = {1,2,3};
    linked_list<int> list(arr, 3);


    SECTION("append"){
        SECTION("to empty"){
            linked_list<int> empty;
            empty.append(0);
            CHECK(empty.at(0) == 0);
            CHECK(empty.first() == 0);
            CHECK(empty.last() == 0);
        }
        SECTION("to existing"){
            list.append(4);
            int expect_arr[] = {1,2,3,4};
            int* app_arr = to_array(list);

            REQUIRE(list.size() == 4);

            CHECK(list.first() == 1);
            CHECK(list.last() == 4);
            CHECK(std::equal(expect_arr, expect_arr + 4, app_arr));
            delete[] app_arr;
        }
        SECTION("append with move") {
            linked_list<std::string> seq;
            std::string s = "hello";
            seq.append(std::move(s));
            CHECK(seq.size() == 1);
            CHECK(seq.first() == "hello");
            CHECK(s.empty());  
        }
    }

    SECTION("prepend"){
        SECTION("to empty"){
            linked_list<int> empty;
            empty.prepend(0);
            
            CHECK(empty.at(0) == 0);
            CHECK(empty.first() == 0);
            CHECK(empty.last() == 0);
        }
        SECTION("to existing"){
            list.prepend(0);
            int expect_arr[] = {0,1,2,3};
            int* app_arr = to_array(list);

            REQUIRE(list.size() == 4);

            CHECK(std::equal(expect_arr, expect_arr + 4, app_arr));
            CHECK(list.first() == 0);
            CHECK(list.last() == 3);
            delete[] app_arr;
        }
        SECTION("prepend with move") {
            linked_list<std::string> seq;
            std::string s = "hello";
            seq.append(std::move(s));
            CHECK(seq.size() == 1);
            CHECK(seq.first() == "hello");
            CHECK(s.empty());  
        }
    }

    SECTION("insert_at"){
        SECTION("to empty"){
            linked_list<int> empty;
            empty.insert_at(0, 0);

            CHECK(empty.at(0) == 0);
            CHECK(empty.first() == 0);
            CHECK(empty.last() == 0);
        }
        SECTION("to existing"){
            list.insert_at(2, 23);
            int expect_arr[] = {1,2,23, 3};
            int* app_arr = to_array(list);

            REQUIRE(list.size() == 4);

            CHECK(std::equal(expect_arr, expect_arr + 4, app_arr));
            CHECK(list.first() == 1);
            CHECK(list.last() == 3);
            delete[] app_arr;
        }
        SECTION("insert with move") {
            linked_list<std::string> seq;
            std::string s = "hello";
            seq.insert_at(0, std::move(s));
            CHECK(seq.size() == 1);
            CHECK(seq.first() == "hello");
            CHECK(s.empty());  
        }
    }
}

TEST_CASE("linked_list accessing and element", "[linked_list]"){
    linked_list<int> list({1,2,3,4});
    const linked_list<int>& cref = list;
    
    SECTION("first"){
        list.first() = 5;
        CHECK(list.first() == 5);
        CHECK(cref.first() == 5);
        CHECK(operator==(list, {5,2,3,4}));
    }
    SECTION("last"){
        list.last() = 5;
        CHECK(list.last() == 5);
        CHECK(cref.last() == 5);
        CHECK(operator==(list, {1,2,3,5}));
    }
    SECTION("at"){
        list.at(2) = 5;
        CHECK(list.at(2) == 5);
        CHECK(cref.at(2) == 5);
        CHECK(operator==(list, {1,2,5,4}));
    }
}

TEST_CASE("linked_list get_sublist", "[linked_list]"){
    int arr[] = {1,2,3,4,5,6,7};
    linked_list<int> list(arr, 7);

    SECTION("middle sublist"){
        linked_list<int> sub = list.get_sublist(2, 5);

        CHECK(operator==(sub, {3,4,5}));
    }
    SECTION("start sublist"){
        linked_list<int> sub = list.get_sublist(0, 4);

        CHECK(operator==(sub, {1,2,3,4}));
    }
    SECTION("end sublist"){
        linked_list<int> sub = list.get_sublist(4, 7);

        CHECK(operator==(sub, {5,6,7}));
    }
    SECTION("full sublist"){
        linked_list<int> sub = list.get_sublist(0, 7);

        CHECK(operator==(sub, {1,2,3,4,5,6,7}));
    }
    SECTION("empty sublist"){
        linked_list<int> sub1 = list.get_sublist(4, 4);
        linked_list<int> sub2 = list.get_sublist(7, 7);
        linked_list<int> sub3 = list.get_sublist(0, 0);

        CHECK(operator==(sub1, {}));
        CHECK(operator==(sub2, {}));
        CHECK(operator==(sub3, {}));
    }
}

TEST_CASE("linked_list clear", "[linked_list]"){
    linked_list<int> list = {1,2,3,4};
    list.clear();

    CHECK(list.size() == 0);
    CHECK_THROWS(list.first());
    CHECK_THROWS(list.last());
}

TEST_CASE("linked_list pop", "[linked_list]"){
    linked_list<int> list = {1,2,3,4,5};

    SECTION("pop_first"){
        list.pop_first();
        list.pop_first();
        CHECK(list.size() == 3);
        CHECK(list.at(0) == 3);
        CHECK(list.at(1) == 4);
        CHECK(list.at(2) == 5);
    }
    SECTION("pop_last"){
        list.pop_last();
        list.pop_last();
        CHECK(list.size() == 3);
        CHECK(list.at(0) == 1);
        CHECK(list.at(1) == 2);
        CHECK(list.at(2) == 3);
    }
    SECTION("pop till empty"){
        list.pop_first();
        list.pop_first();
        list.pop_last();
        list.pop_last();
        list.pop_first();
        CHECK(list.size() == 0);
        list.append(5);
        CHECK(list.first() == 5);
    }
}

TEST_CASE("linked_list iterator compares positions", "[linked_list][list_operations]") {

    linked_list<int> list{1, 2};
    const auto& const_list = list;
    auto position = const_list.begin();
    const auto copy = position;

    CHECK(position == copy);
    ++position;
    CHECK(position != copy);
}

namespace {

struct immovable_value {
    int value;

    explicit immovable_value(int first, int second) : value(first + second) {

        if (first < 0) {
            throw std::invalid_argument("negative first argument");
        }
    }

    immovable_value(const immovable_value&) = delete;
    immovable_value(immovable_value&&) = delete;
};

}

TEST_CASE("linked_list emplace_front constructs the new first element in place",
          "[linked_list][list_operations]") {

    linked_list<immovable_value> list;
    list.emplace_front(2, 3);

    auto& inserted = list.emplace_front(4, 5);

    auto position = list.begin();
    REQUIRE(position != list.end());
    CHECK(&inserted == &*position);
    CHECK((*position).value == 9);
    ++position;
    REQUIRE(position != list.end());
    CHECK((*position).value == 5);
    CHECK(list.size() == 2);
}

TEST_CASE("linked_list emplace_back constructs the new last element in place",
          "[linked_list][list_operations]") {

    linked_list<immovable_value> list;
    list.emplace_back(2, 3);

    auto& inserted = list.emplace_back(4, 5);

    auto position = list.begin();
    REQUIRE(position != list.end());
    CHECK((*position).value == 5);
    ++position;
    REQUIRE(position != list.end());
    CHECK(&inserted == &*position);
    CHECK((*position).value == 9);
    CHECK(list.size() == 2);
}

TEST_CASE("linked_list preserves its elements after failed emplacement",
          "[linked_list][list_operations]") {

    linked_list<immovable_value> list;
    auto& original = list.emplace_back(2, 3);

    SECTION("front") {

        CHECK_THROWS_AS(list.emplace_front(-1, 0), std::invalid_argument);
    }

    SECTION("back") {

        CHECK_THROWS_AS(list.emplace_back(-1, 0), std::invalid_argument);
    }

    CHECK(list.size() == 1);
    CHECK(&list.first() == &original);
    CHECK(&list.last() == &original);
}

TEST_CASE("linked_list removes only the selected position", "[linked_list][list_operations]") {

    linked_list<int> list{1, 2, 3};
    auto position = list.begin();
    std::vector<int> expected;

    SECTION("head") {

        expected = {2, 3};
    }

    SECTION("middle") {

        ++position;
        expected = {1, 3};
    }

    SECTION("tail") {

        ++position;
        ++position;
        expected = {1, 2};
    }

    list.remove(position);

    std::vector<int> remaining;
    for (int value : list) {
        remaining.push_back(value);
    }

    CHECK(remaining == expected);
    CHECK(list.size() == expected.size());
    CHECK(list.first() == expected.front());
    CHECK(list.last() == expected.back());
    list.pop_last();
    CHECK(list.last() == expected.front());
}

TEST_CASE("linked_list can be reused after removing its only element",
          "[linked_list][list_operations]") {

    linked_list<int> list{1};

    list.remove(list.begin());

    CHECK(list.begin() == list.end());
    CHECK(list.size() == 0);

    auto& inserted = list.emplace_back(2);
    CHECK(&list.first() == &inserted);
    CHECK(&list.last() == &inserted);
}
