#include "../src/main.hpp"

std::string InMemoryUserRepository::GenerateId() {
    return std::to_string(currentId++);
}

User InMemoryUserRepository::Create(const User& userData) {
    User user{ GenerateId(), userData.Email, userData.Name, std::chrono::system_clock::now() };
    users[user.Id] = user;
    return user;
}

std::optional<User> InMemoryUserRepository::FindById(const std::string& id) {
    if (users.find(id) != users.end()) {
        return users[id];
    }
    return std::nullopt;
}

std::optional<User> InMemoryUserRepository::FindByEmail(const std::string& email) {
    for (const auto& [_, user] : users) {
        if (user.Email == email) {
            return user;
        }
    }
    return std::nullopt;
}

bool InMemoryUserRepository::Update(const std::string& id, const User& user) {
    if (users.find(id) != users.end()) {
        users[id] = user;
        return true;
    }
    return false;
}

bool InMemoryUserRepository::Delete(const std::string& id) {
    return users.erase(id) > 0;
}

std::vector<User> InMemoryUserRepository::FindAll() {
    std::vector<User> allUsers;
    for (const auto& [_, user] : users) {
        allUsers.push_back(user);
    }
    return allUsers;
}

std::string GenerateGlobalId() {
    static int id = 1;
    return std::to_string(id++);
}

UserService::UserService(IUserRepository* repository) : repository(repository) {}

User UserService::RegisterUser(const std::string& email, const std::string& name) {
    // TODO: Make the test pass
    // HINT: Use repository->FindByEmail
    if(repository->FindByEmail(email).has_value())
    {
        throw std::runtime_error("User with this email already exists");
    }
    User user{ GenerateGlobalId(), email, name, std::chrono::system_clock::now() };
    repository->Create(user);
    return user;
}