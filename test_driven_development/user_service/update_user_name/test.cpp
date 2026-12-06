#include <gtest/gtest.h>
#include "../src/main.hpp"

class UserServiceTests : public ::testing::Test {
protected:
    std::shared_ptr<InMemoryUserRepository> userRepository;
    std::shared_ptr<UserService> userService;

    void SetUp() override {
        userRepository = std::make_shared<InMemoryUserRepository>();
        userService = std::make_shared<UserService>(userRepository);
    }
};

TEST_F(UserServiceTests, RegisterUser_ShouldCreateNewUserSuccessfully) {
    auto user = userService->registerUser("test@example.com", "Test User");

    EXPECT_EQ("test@example.com", user->getEmail());
    EXPECT_EQ("Test User", user->getName());
    EXPECT_FALSE(user->getId().empty());

    auto repositoryUsers = userRepository->findAll();
    EXPECT_EQ(1, repositoryUsers.size());
    EXPECT_EQ("Test User", repositoryUsers[0]->getName());
}

TEST_F(UserServiceTests, RegisterUser_ShouldNotAllowDuplicateEmails) {
    userService->registerUser("test@example.com", "Test User");

    EXPECT_THROW(userService->registerUser("test@example.com", "Another User"), std::runtime_error);
}

TEST_F(UserServiceTests, UpdateUserName_ShouldUpdateUserName_Successfully) {
    // Arrange
    // TODO: Register a user with 'test@example.com', 'Test User'
  auto user = userService->registerUser("test@example.com", "Test User");
    // Act
    // TODO: Call userService->updateUserName(user->getId(), "New Name");
    auto newR =   userService->updateUserName(user->getId(), "New Name");
    // Assert
    // TODO: Assert the updated user's name, email, and id
     EXPECT_EQ("New Name",newR ->getName());
     EXPECT_EQ("test@example.com",newR ->getEmail());
     EXPECT_EQ(user->getId(), newR->getId());
}