#include "uniq_ptr.h"
#include <gtest/gtest.h>
#include <memory>

TEST(Array, BaisicArr) {
    EXPECT_FALSE(is_arr<int>::value);
    EXPECT_TRUE(is_arr<int[42]>::value);
    EXPECT_TRUE(is_arr<double[42]>::value);
    EXPECT_TRUE(is_arr<char[42]>::value);
    EXPECT_TRUE(is_arr<std::string[42]>::value);
}

TEST(Example, Basic) {
    UniquePointer<int> ptr(new int(42));
    EXPECT_EQ(*ptr.get(), 42);
}

TEST(Example, BasicZero) {
    UniquePointer<int> ptr;
    EXPECT_EQ(ptr.get(), nullptr);
}

TEST(Example, MoveConstructor) {
    UniquePointer<int> ptr1(new int(42));
    UniquePointer<int> ptr2(std::move(ptr1));
    EXPECT_EQ(ptr1.get(), nullptr);
    EXPECT_EQ(*ptr2, 42);
}

TEST(AssignmentTest, MoveAssignment) {
    UniquePointer<int> ptr1(new int(42));
    UniquePointer<int> ptr2;
    ptr2 = std::move(ptr1);
    EXPECT_EQ(ptr1.get(), nullptr);
    EXPECT_EQ(*ptr2, 42);
}


TEST(AssignmentTest, RawAssignment) {
    UniquePointer<int> ptr;
    ptr = new int(42);
    EXPECT_EQ(*ptr, 42);
}

TEST(ObserverTest, DerefOper) {
    UniquePointer<int> ptr(new int(4));
    *ptr = 42;
    EXPECT_EQ(*ptr, 42);
}

TEST(ObserverTest, Get) {
    int* raw_ptr = new int(42);
    UniquePointer<int> ptr(raw_ptr);
    EXPECT_EQ(ptr.get(), raw_ptr);
    EXPECT_EQ(*ptr.get(), 42);
}

TEST(ObserverTest, BoolOperator) {
    UniquePointer<int> ptr1(new int(42));
    UniquePointer<int> ptr2;
    EXPECT_TRUE(ptr1);
    EXPECT_FALSE(ptr2);
}

TEST(ModifierTest, Release) {
    int* raw_ptr = new int(42);
    UniquePointer<int> ptr(raw_ptr);

    int* released_ptr = ptr.release();
    EXPECT_EQ(ptr.get(), nullptr);
    EXPECT_EQ(*released_ptr, 42);
    delete released_ptr;
}

TEST(ModifierTest, ResetNew) {
    UniquePointer<int> ptr(new int(4));
    ptr.reset(new int(42));
    EXPECT_EQ(*ptr, 42);
}

TEST(ModifierTest, ResetZero) {
    UniquePointer<int> ptr(new int(42));
    ptr.reset();
    EXPECT_EQ(ptr.get(), nullptr);
}

TEST(ModifierTest, Swap) {
    UniquePointer<int> ptr1(new int(2));
    UniquePointer<int> ptr2(new int(4));
    ptr1.swap(ptr2);
    EXPECT_EQ(*ptr1, 4);
    EXPECT_EQ(*ptr2, 2);
}

TEST(ModifierTest, MakeUnique) {
    auto ptr = make_unique<int>(42);
    auto ptr2 = make_unique<double>(4.2);
    auto ptr3 = make_unique<char>('c');
    EXPECT_EQ(*ptr, 42);
    EXPECT_EQ(*ptr2, 4.2);
    EXPECT_EQ(*ptr3, 'c');
}
/*
TEST(Error, Error) {
    int* ptr = new int(42);
    EXPECT_EQ(*ptr, 42);
}
*/

TEST(UniquePointerTest, SizeOptimization) {
    struct Empty {
        void operator()(int*) const {}
    };

    struct NonEmpty {
        int x;
        void operator()(int*) const {}
    };

    std::cout << "std::unique_ptr<int>: " << sizeof(std::unique_ptr<int>) << std::endl;
    std::cout << "size Empty>: " << sizeof(UniquePointer<int, Empty>) << std::endl;
    std::cout << "size NonEmpty>: " << sizeof(UniquePointer<int, NonEmpty>) << std::endl;
    std::cout << "size of UniquePointer<int>: " << sizeof(UniquePointer<int>) << std::endl;
}

int main(int argc, char *argv[]) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}