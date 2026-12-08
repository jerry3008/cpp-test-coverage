#include <gtest/gtest.h>
#include <future>
#include "../src/main.hpp"

class UserServiceTests : public ::testing::Test {
protected:
    UserService* userService;
    InMemoryUserRepository* userRepository;

    void SetUp() override {
        userRepository = new InMemoryUserRepository();
        userService = new UserService(userRepository);
    }

    void TearDown() override {
        delete userService;
        delete userRepository;
    }
};

TEST_F(UserServiceTests, RegisterUser_ShouldCreateNewUserSuccessfully) {
    auto user = userService->RegisterUser("test@example.com", "Test User").get();
    
    EXPECT_EQ("test@example.com", user.Email);
    EXPECT_EQ("Test User", user.Name);
    EXPECT_FALSE(user.Id.empty());
    
    auto repositoryUsers = userRepository->FindAll().get();
    EXPECT_EQ(1, repositoryUsers.size());
    EXPECT_EQ("Test User", repositoryUsers[0].Name);
}

TEST_F(UserServiceTests, RegisterUser_ShouldNotAllowDuplicateEmails) {
    userService->RegisterUser("test@example.com", "Test User").get();

    EXPECT_THROW({
        userService->RegisterUser("test@example.com", "Another User").get();
    }, std::runtime_error);
}

TEST_F(UserServiceTests, UpdateUserName_ShouldUpdateUserName_Successfully) {
    auto user = userService->RegisterUser("test@example.com", "Test User").get();
    
    auto updated = userService->UpdateUserName(user.Id, "New Name").get();

    EXPECT_EQ("New Name", updated.Name);
    EXPECT_EQ("test@example.com", updated.Email);
    EXPECT_EQ(user.Id, updated.Id);
}

TEST_F(UserServiceTests, UpdateUserName_ThrowsErrorWhenUserNotFound) {
    EXPECT_THROW({
        userService->UpdateUserName("999", "New Name").get();
    }, std::runtime_error);
}

TEST_F(UserServiceTests, DeactivateUser_ShouldDeleteUserSuccessfully) {
    auto user = userService->RegisterUser("test@example.com", "Test User").get();

    bool result = userService->DeactivateUser(user.Id).get();

    EXPECT_TRUE(result);
    auto foundUser = userRepository->FindById(user.Id).get();
    EXPECT_TRUE(foundUser.Id.empty());
}

TEST_F(UserServiceTests, DeactivateUser_ShouldThrowException_WhenUserDoesNotExist) {
    EXPECT_THROW({
        userService->DeactivateUser("999").get();
    }, std::runtime_error);
}