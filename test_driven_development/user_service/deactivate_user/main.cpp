#include "main.hpp"
#include <stdexcept>

UserService::UserService(IUserRepository* repository) : repository(repository) {}

User UserService::RegisterUser(const std::string& email, const std::string& name) {
    User existing = repository->FindByEmail(email);
    if (!existing.Email.empty()) {
        throw std::runtime_error("User with this email already exists");
    }
    return repository->Create(User{"", email, name, std::chrono::system_clock::now()});
}

User UserService::UpdateUserName(const std::string& id, const std::string& newName) {
    User user = repository->FindById(id);
    if (user.Email.empty()) {
        throw std::runtime_error("User not found");
    }
    return repository->Update(id, User{"", user.Email, newName, user.CreatedAt});
}

// TODO: Implement bool DeactivateUser(const std::string& id)
bool UserService:: DeactivateUser(const std::string& id)
{
    return repository->Delete(id);
}
InMemoryUserRepository::InMemoryUserRepository() : currentId(1) {}

std::string InMemoryUserRepository::GenerateId() {
    return std::to_string(currentId++);
}

User InMemoryUserRepository::Create(User userData) {
    std::string id = GenerateId();
    userData.Id = id;
    users[id] = userData;
    return userData;
}

User InMemoryUserRepository::FindById(const std::string& id) {
    auto it = users.find(id);
    if (it != users.end()) {
        return it->second;
    }
    return User{};
}

User InMemoryUserRepository::FindByEmail(const std::string& email) {
    auto it = std::find_if(users.begin(), users.end(),
                           [&](const auto& pair) { return pair.second.Email == email; });
    if (it != users.end()) {
        return it->second;
    }
    return User{};
}

User InMemoryUserRepository::Update(const std::string& id, User data) {
    auto it = users.find(id);
    if (it != users.end()) {
        it->second.Name = data.Name;
        return it->second;
    }
    return User{};
}

bool InMemoryUserRepository::Delete(const std::string& id) {
    return users.erase(id) > 0;
}

std::vector<User> InMemoryUserRepository::FindAll() {
    std::vector<User> allUsers;
    for (const auto& pair : users) {
        allUsers.push_back(pair.second);
    }
    return allUsers;
}

void InMemoryUserRepository::Clear() {
    users.clear();
    currentId = 1;
}