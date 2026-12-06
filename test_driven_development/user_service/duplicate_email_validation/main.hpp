#ifndef MAIN_HPP_
#define MAIN_HPP_

#include <string>
#include <chrono>
#include <optional>
#include <vector>
#include <unordered_map>

struct User {
    std::string Id;
    std::string Email;
    std::string Name;
    std::chrono::system_clock::time_point CreatedAt;
};

class IUserRepository {
public:
    virtual ~IUserRepository() = default;
    virtual User Create(const User& user) = 0;
    virtual std::optional<User> FindById(const std::string& id) = 0;
    virtual std::optional<User> FindByEmail(const std::string& email) = 0;
    virtual bool Update(const std::string& id, const User& user) = 0;
    virtual bool Delete(const std::string& id) = 0;
    virtual std::vector<User> FindAll() = 0;
};

class InMemoryUserRepository : public IUserRepository {
private:
    std::unordered_map<std::string, User> users;
    int currentId = 1;

    std::string GenerateId();

public:
    User Create(const User& userData) override;
    std::optional<User> FindById(const std::string& id) override;
    std::optional<User> FindByEmail(const std::string& email) override;
    bool Update(const std::string& id, const User& user) override;
    bool Delete(const std::string& id) override;
    std::vector<User> FindAll() override;
};

std::string GenerateGlobalId();

class UserService {
private:
    IUserRepository* repository;

public:
    explicit UserService(IUserRepository* repository);
    User RegisterUser(const std::string& email, const std::string& name);
};

#endif  // MAIN_HPP_