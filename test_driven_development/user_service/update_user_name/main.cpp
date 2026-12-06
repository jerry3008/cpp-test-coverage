#include "main.hpp"
#include <stdexcept>
#include <memory>
#include <ctime>
#include <sstream>

// Initialize static member
unsigned int InMemoryUserRepository::currentId = 1;

// User implementation
User::User(const std::string& email, const std::string& name)
    : email(email), name(name) {
    setCreatedAt();
}

std::string User::getId() const { return id; }
void User::setId(const std::string& id) { this->id = id; }

std::string User::getEmail() const { return email; }
void User::setEmail(const std::string& email) { this->email = email; }

std::string User::getName() const { return name; }
void User::setName(const std::string& name) { this->name = name; }

std::string User::getCreatedAt() const { return createdAt; }
void User::setCreatedAt() {
    time_t now = time(nullptr);
    this->createdAt = std::to_string(now);
}

// InMemoryUserRepository implementation
std::string InMemoryUserRepository::generateId() {
    return std::to_string(currentId++);
}

std::shared_ptr<User> InMemoryUserRepository::create(std::shared_ptr<User> user) {
    user->setId(generateId());
    users[user->getId()] = user;
    return user;
}

std::shared_ptr<User> InMemoryUserRepository::findById(const std::string& id) {
    auto it = users.find(id);
    return (it != users.end()) ? it->second : nullptr;
}

std::shared_ptr<User> InMemoryUserRepository::findByEmail(const std::string& email) {
    for (auto& pair : users) {
        if (pair.second->getEmail() == email) {
            return pair.second;
        }
    }
    return nullptr;
}

std::shared_ptr<User> InMemoryUserRepository::update(const std::string& id, std::shared_ptr<User> updatedUser) {
    auto it = users.find(id);
    if (it != users.end()) {
        auto existing = it->second;
        
        // Preserve the ID
        updatedUser->setId(id);
        
        // Update the user in the map
        users[id] = updatedUser;
        return updatedUser;
    }
    return nullptr;
}

bool InMemoryUserRepository::deleteById(const std::string& id) {
    return users.erase(id) > 0;
}

std::vector<std::shared_ptr<User>> InMemoryUserRepository::findAll() {
    std::vector<std::shared_ptr<User>> result;
    for (auto& pair : users) {
        result.push_back(pair.second);
    }
    return result;
}

void InMemoryUserRepository::clear() {
    users.clear();
}

// UserService implementation
UserService::UserService(std::shared_ptr<IUserRepository> repository)
    : repository(repository) {}

std::shared_ptr<User> UserService::registerUser(const std::string& email, const std::string& name) {
    auto existing = this->repository->findByEmail(email);
    if (existing != nullptr) {
        throw std::runtime_error("User with this email already exists");
    }
    return this->repository->create(std::make_shared<User>(email, name));
}



std::shared_ptr<User> UserService::updateUserName(const std::string& id, const std::string& newName)
{
    auto user =  this -> repository->findById(id);
    if(user == nullptr)
    {
        throw std::runtime_error("User not found");
    }
    auto updatedUser = std::make_shared<User>(user->getEmail(), newName);
    updatedUser->setId(id);
    return this->repository->update(id, updatedUser);
}