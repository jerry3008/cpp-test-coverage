#include "../src/main.hpp"

std::string InMemoryUserRepository::GenerateId() {
    return std::to_string(currentId++);
}

User InMemoryUserRepository::Create(const User& userData) {
    User user = userData;
    user.Id = GenerateId();
    user.CreatedAt = std::chrono::system_clock::now();
    users[user.Id] = user;
    return user;
}

User InMemoryUserRepository::FindById(const std::string& id) {
    return users[id];
}

User InMemoryUserRepository::FindByEmail(const std::string& email) {
    for (const auto& pair : users) {
        if (pair.second.Email == email) {
            return pair.second;
        }
    }
    return User{};
}

User InMemoryUserRepository::Update(const std::string& id, const User& data) {
    auto& existing = users[id];
    existing.Email = data.Email.empty() ? existing.Email : data.Email;
    existing.Name = data.Name.empty() ? existing.Name : data.Name;
    return existing;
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

UserService::UserService(IUserRepository* repository) : repository(repository) {}
User UserService::RegisterUser(const std::string& email, const std::string& name)
{
    User user;
    user.Email = email;
    user.Name = name;
    return repository->Create(user);
}
// TODO: Implement the RegisterUser method