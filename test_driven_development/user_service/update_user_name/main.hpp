#ifndef MAIN_HPP_
#define MAIN_HPP_

#include <memory>
#include <string>
#include <map>
#include <vector>

class User {
public:
    User(const std::string& email, const std::string& name);

    std::string getId() const;
    void setId(const std::string& id);

    std::string getEmail() const;
    void setEmail(const std::string& email);

    std::string getName() const;
    void setName(const std::string& name);

    std::string getCreatedAt() const;
    void setCreatedAt();

private:
    std::string id;
    std::string email;
    std::string name;
    std::string createdAt;
};

class IUserRepository {
public:
    virtual std::shared_ptr<User> create(std::shared_ptr<User> user) = 0;
    virtual std::shared_ptr<User> findById(const std::string& id) = 0;
    virtual std::shared_ptr<User> findByEmail(const std::string& email) = 0;
    virtual std::shared_ptr<User> update(const std::string& id, std::shared_ptr<User> user) = 0;
    virtual bool deleteById(const std::string& id) = 0;
    virtual std::vector<std::shared_ptr<User>> findAll() = 0;
    virtual void clear() = 0;

    virtual ~IUserRepository() = default;
};

class InMemoryUserRepository : public IUserRepository {
public:
    std::shared_ptr<User> create(std::shared_ptr<User> user) override;
    std::shared_ptr<User> findById(const std::string& id) override;
    std::shared_ptr<User> findByEmail(const std::string& email) override;
    std::shared_ptr<User> update(const std::string& id, std::shared_ptr<User> user) override;
    bool deleteById(const std::string& id) override;
    std::vector<std::shared_ptr<User>> findAll() override;
    void clear() override;

private:
    std::string generateId();
    static unsigned int currentId;
    std::map<std::string, std::shared_ptr<User>> users;
};

class UserService {
public:
    UserService(std::shared_ptr<IUserRepository> repository);
    std::shared_ptr<User> registerUser(const std::string& email, const std::string& name);
    std::shared_ptr<User> updateUserName(const std::string& id, const std::string& newName);

private:
    std::shared_ptr<IUserRepository> repository;
};

#endif  // MAIN_HPP_