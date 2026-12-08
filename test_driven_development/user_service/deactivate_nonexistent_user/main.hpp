#ifndef MAIN_HPP_
#define MAIN_HPP_

#include <string>
#include <future>
#include <unordered_map>
#include <vector>
#include <chrono>

class User {
public:
    std::string Id;
    std::string Email;
    std::string Name;
    std::chrono::system_clock::time_point CreatedAt;

    User() = default;
    User(std::string email, std::string name);
};

class IUserRepository {
public:
    virtual ~IUserRepository() = default;
    virtual std::future<User> Create(const User& user) = 0;
    virtual std::future<User> FindById(const std::string& id) = 0;
    virtual std::future<User> FindByEmail(const std::string& email) = 0;
    virtual std::future<User> Update(const std::string& id, const User& user) = 0;
    virtual std::future<bool> Delete(const std::string& id) = 0;
    virtual std::future<std::vector<User>> FindAll() = 0;
    virtual void Clear() = 0;
};

class InMemoryUserRepository : public IUserRepository {
private:
    std::unordered_map<std::string, User> users;
    int currentId = 1;

    std::string GenerateId();

public:
    std::future<User> Create(const User& userData) override;
    std::future<User> FindById(const std::string& id) override;
    std::future<User> FindByEmail(const std::string& email) override;
    std::future<User> Update(const std::string& id, const User& user) override;
    std::future<bool> Delete(const std::string& id) override;
    std::future<std::vector<User>> FindAll() override;
    void Clear() override;
};

class UserService {
private:
    IUserRepository* _repository;

public:
    explicit UserService(IUserRepository* repository);
    std::future<User> RegisterUser(const std::string& email, const std::string& name);
    std::future<User> UpdateUserName(const std::string& id, const std::string& newName);
    std::future<bool> DeactivateUser(const std::string& id);
};

#endif  // MAIN_HPP_