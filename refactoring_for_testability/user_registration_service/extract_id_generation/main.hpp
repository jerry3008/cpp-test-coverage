#ifndef MAIN_HPP
#define MAIN_HPP

#include <string>
#include <regex>
#include <stdexcept>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>

// --- Data Structures ---
struct Address {
    std::string street;
    std::string city;
    std::string country;
    std::string postalCode;
};

struct UserData {
    std::string username;
    std::string email;
    std::string password;
    std::string dateOfBirth;
    Address address;
};

struct RegistrationResponse {
    bool success;
    std::string message;
    std::string userId;
    
    RegistrationResponse(bool s, const std::string& m, const std::string& id)
        : success(s), message(m), userId(id) {}
};

class ValidationException : public std::exception {
private:
    std::string msg;
public:
    ValidationException(const std::string& message) : msg(message) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

// TODO: Add IIDGenerator interface with virtual destructor and Generate() method
class IIDGenerator
{
    private:
    
    public:
    virtual  ~IIDGenerator() = default;
    virtual std::string Generate() = 0;
};

class RandomIDGenerator : public IIDGenerator {
public:
    RandomIDGenerator();
    std::string Generate() override;
};
// TODO: Add RandomIDGenerator class that implements IIDGenerator
// - Should have a constructor that initializes random seed
// - Should have Generate() method that returns a string like "USER_" + hex formatted random number

// --- Data Store Interface ---
class IDataStore {
public:
    virtual ~IDataStore() = default;
    // TODO: Update Store method to take userId as first parameter
    virtual void Store(const std::string& userId, const UserData& userData)  = 0;
};

// --- User Validation ---
class UserValidator {
private:
    void ValidateUsername(const std::string& username);
    void ValidateEmail(const std::string& email);
    void ValidatePassword(const std::string& password);
    void ValidateDateOfBirth(const std::string& dateOfBirth);
public:
    void ValidateUserData(const UserData& userData);
};

// --- Address Validation ---
class AddressValidator {
private:
    void ValidateStreet(const std::string& street);
    void ValidateCity(const std::string& city);
    void ValidateCountry(const std::string& country);
    void ValidatePostalCode(const std::string& postalCode);
public:
    void ValidateAddress(const Address& address);
};

// --- Data Normalization ---
class DataNormalizer {
public:
    UserData NormalizeUserData(const UserData& userData);
private:
    std::string Trim(const std::string& s);
    std::string ToLower(const std::string& s);
    std::string ToUpper(const std::string& s);
    std::string FormatDate(const std::string& date);
    Address NormalizeAddress(const Address& address);
};

// --- Registration Service ---
class UserRegistrationService {
private:
    IDataStore* dataStore;
    // TODO: Add IIDGenerator* idGenerator; member variable
    UserValidator userValidator;
    AddressValidator addressValidator;
    DataNormalizer dataNormalizer;
    IIDGenerator* idGenerator;
    
public:
    // TODO: Update constructor to take IIDGenerator* generator parameter
    UserRegistrationService(IDataStore* store, IIDGenerator* generator)
        : dataStore(store), idGenerator(generator){}
    
    RegistrationResponse ProcessUserRegistration(const UserData& userData);
};

#endif // MAIN_HPP