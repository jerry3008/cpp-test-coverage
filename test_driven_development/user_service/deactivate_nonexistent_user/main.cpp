#include "main.hpp"
#include <future>
#include <stdexcept>

User::User(std::string email, std::string name) : Email(email), Name(name) {}

std::string InMemoryUserRepository::GenerateId() {
    return std::to_string(currentId++);
}

std::future<User> InMemoryUserRepository::Create(const User& userData) {
    return std::async(std::launch::async, [this, userData]() {
        User user;
        user.Id = GenerateId();
        user.Email = userData.Email;
        user.Name = userData.Name;
        user.CreatedAt = std::chrono::system_clock::now();
        users[user.Id] = user;
        return user;
    });
}

std::future<User> InMemoryUserRepository::FindById(const std::string& id) {
    return std::async(std::launch::async, [this, id]() {
        auto it = users.find(id);
        return it != users.end() ? it->second : User();
    });
}

std::future<User> InMemoryUserRepository::FindByEmail(const std::string& email) {
    return std::async(std::launch::async, [this, email]() {
        for (const auto& kv : users) {
            if (kv.second.Email == email) {
                return kv.second;
            }
        }
        return User();
    });
}

std::future<User> InMemoryUserRepository::Update(const std::string& id, const User& data) {
    return std::async(std::launch::async, [this, id, data]() {
        auto it = users.find(id);
        if (it != users.end()) {
            User updated = it->second;
            updated.Name = data.Name.empty() ? updated.Name : data.Name;
            users[id] = updated;
            return updated;
        }
        return User();
    });
}

std::future<bool> InMemoryUserRepository::Delete(const std::string& id) {
    return std::async(std::launch::async, [this, id]() {
        return users.erase(id) > 0;
    });
}

std::future<std::vector<User>> InMemoryUserRepository::FindAll() {
    return std::async(std::launch::async, [this]() {
        std::vector<User> allUsers;
        for (const auto& kv : users) {
            allUsers.push_back(kv.second);
        }
        return allUsers;
    });
}

void InMemoryUserRepository::Clear() {
    users.clear();
    currentId = 1;
}

UserService::UserService(IUserRepository* repository) : _repository(repository) {}

std::future<User> UserService::RegisterUser(const std::string& email, const std::string& name) {
    return std::async(std::launch::async, [this, email, name]() {
        auto existing = _repository->FindByEmail(email).get();
        if (!existing.Id.empty()) {
            throw std::runtime_error("User with this email already exists");
        }
        return _repository->Create(User(email, name)).get();
    });
}

std::future<User> UserService::UpdateUserName(const std::string& id, const std::string& newName) {
    return std::async(std::launch::async, [this, id, newName]() {
        auto user = _repository->FindById(id).get();
        if (user.Id.empty()) {
            throw std::runtime_error("User not found");
        }
        return _repository->Update(id, User("", newName)).get();
    });
}

std::future<bool> UserService::DeactivateUser(const std::string& id) 
{
    return std::async(std::launch::async, [this, id](){
       auto user = _repository->FindById(id).get();
       if(user.Id.empty())
       {
        throw std::runtime_error("User not found");
       } 
       return _repository->Delete(id).get();
    });
}