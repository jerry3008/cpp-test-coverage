#include <gtest/gtest.h>
#include "../src/main.hpp"

class UserServiceTests : public ::testing::Test {
protected:
    InMemoryUserRepository userRepository;
    UserService userService;

    UserServiceTests() : userService(&userRepository) {}

    void SetUp() override {
        userRepository.Clear();
    }
};

TEST_F(UserServiceTests, RegisterUser_ShouldCreateNewUserSuccessfully) {
    // Act
    // TODO: Call userService.RegisterUser on "test@example.com", "Test User" to return a User
    User user = userService.RegisterUser("test@example.com", "Test User");
    // Assert
    // TODO: Assert that user.Email is "test@example.com"
    // TODO: Assert that user.Name is "Test User"
    // TODO: Assert that user.Id is not empty
    // TODO: Assert that user.CreatedAt is a valid time point
    
     EXPECT_EQ("test@example.com", user.Email);
    EXPECT_EQ("Test User", user.Name);
    EXPECT_FALSE(user.Id.empty());
    EXPECT_TRUE(user.CreatedAt.time_since_epoch().count() > 0);

    // TODO: Check the InMemoryUserRepository to verify
    //       - One item was added
    //       - It was the "Test User"
}