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
    User user = userService.RegisterUser("test@example.com", "Test User");

    // Assert
    EXPECT_EQ("test@example.com", user.Email);
    EXPECT_EQ("Test User", user.Name);
    EXPECT_FALSE(user.Id.empty());

    auto repositoryUsers = userRepository.FindAll();
    ASSERT_EQ(1, repositoryUsers.size());
    EXPECT_EQ("Test User", repositoryUsers[0].Name);
}

TEST_F(UserServiceTests, RegisterUser_ShouldNotAllowDuplicateEmails) {
    // Arrange
    userService.RegisterUser("test@example.com", "Test User");

    // Act & Assert
    EXPECT_THROW(userService.RegisterUser("test@example.com", "Another User"), std::runtime_error);
}

TEST_F(UserServiceTests, UpdateUserName_ShouldUpdateUserName_Successfully) {
    // Arrange
    User user = userService.RegisterUser("test@example.com", "Test User");

    // Act
    User updated = userService.UpdateUserName(user.Id, "New Name");

    // Assert
    EXPECT_EQ("New Name", updated.Name);
    EXPECT_EQ("test@example.com", updated.Email);
    EXPECT_EQ(user.Id, updated.Id);
}

TEST_F(UserServiceTests, UpdateUserName_ThrowsErrorWhenUserNotFound) {
    // Act & Assert
    EXPECT_THROW(userService.UpdateUserName("999", "New Name"), std::runtime_error);
}

TEST_F(UserServiceTests, DeactivateUser_ShouldDeleteUserSuccessfully) {
    // Arrange
    // TODO: Register a user with 'test@example.com', 'Test User'
    User user = userService.RegisterUser("test@example.com", "Test User");
    // Act
    // TODO: deactivate the user with DeactivateUser(id)
    bool result = userService.DeactivateUser(user.Id);
    
    
    EXPECT_TRUE(result);
    User foundUser = userRepository.FindById(user.Id);
    EXPECT_TRUE(foundUser.Email.empty());
    // Assert
    // TODO: expect result to be true
    // TODO: Use the userRepository.FindById to find the user
    // TODO: Expect found user to be empty
}