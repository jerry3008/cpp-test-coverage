#include <gtest/gtest.h>
#include "../src/main.hpp"

class UserServiceTests : public ::testing::Test {
protected:
    std::unique_ptr<UserService> userService;
    std::unique_ptr<InMemoryUserRepository> userRepository;

    void SetUp() override {
        userRepository = std::make_unique<InMemoryUserRepository>();
        userService = std::make_unique<UserService>(userRepository.get());
    }
};

TEST_F(UserServiceTests, RegisterUser_ShouldCreateNewUserSuccessfully) {
    // Act
    auto user = userService->RegisterUser("test@example.com", "Test User");

    // Assert
    EXPECT_EQ("test@example.com", user.Email);
    EXPECT_EQ("Test User", user.Name);
    EXPECT_NE("", user.Id);
    EXPECT_TRUE(user.CreatedAt <= std::chrono::system_clock::now());

    auto repositoryUsers = userRepository->FindAll();
    EXPECT_EQ(1, repositoryUsers.size());
    EXPECT_EQ("Test User", repositoryUsers[0].Name);
}

TEST_F(UserServiceTests, RegisterUser_ShouldNotAllowDuplicateEmails) {
    // Arrange
    // TODO: Register a user with 'test@example.com', 'Test User'
     auto user = userService->RegisterUser("test@example.com", "Test User");
    // Act & Assert
    // TODO: Assert that an exception is thrown when the same email is used
    EXPECT_THROW(userService->RegisterUser("test@example.com", "Test User"), std::runtime_error);
}