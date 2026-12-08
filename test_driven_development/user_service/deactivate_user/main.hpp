#ifndef MAIN_HPP
#define MAIN_HPP

#include <string>
#include <vector>
#include <map>
#include <chrono>

struct User {
    std::string Id;
    std::string Email;
    std::string Name;
    std::chrono::system_clock::time_point CreatedAt;

    User(const std::string& id, const std::string& email, const std::string& name, std::chrono::system_clock::time_point createdAt)
        : Id(id), Email(email), Name(name), CreatedAt(createdAt) {}
    User() = default;
};

class IUserRepository {
public:
    virtual ~IUserRepository() = default;
    virtual User Create(User user) = 0;
    virtual User FindById(const std::string& id) = 0;
    virtual User FindByEmail(const std::string& email) = 0;
    virtual User Update(const std::string& id, User user) = 0;
    virtual bool Delete(const std::string& id) = 0;
    virtual std::vector<User> FindAll() = 0;
};

class InMemoryUserRepository : public IUserRepository {
public:
    InMemoryUserRepository();

    User Create(User userData) override;
    User FindById(const std::string& id) override;
    User FindByEmail(const std::string& email) override;
    User Update(const std::string& id, User data) override;
    bool Delete(const std::string& id) override;
    std::vector<User> FindAll() override;
    void Clear();

private:
    std::map<std::string, User> users;
    int currentId;

    std::string GenerateId();
};

class UserService {
public:
    explicit UserService(IUserRepository* repository);

    User RegisterUser(const std::string& email, const std::string& name);
    User UpdateUserName(const std::string& id, const std::string& newName);
    bool DeactivateUser(const std::string& id);

private:
    IUserRepository* repository;
};

#endif  // MAIN_HPP