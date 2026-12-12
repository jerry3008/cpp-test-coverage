#ifndef MAIN_HPP
#define MAIN_HPP

#include <string>
#include <regex>
#include <stdexcept>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <algorithm>

// --- Data Structures ---
struct UserData {
    std::string username;
    std::string email;
    std::string password;
    std::string dateOfBirth;
    struct Address {
        std::string street;
        std::string city;
        std::string country;
        std::string postalCode;
    } address;
};

struct RegistrationResponse {
    bool success;
    std::string message;
    std::string userId;
};

class IDataStore {
public:
    virtual void store(const UserData& userData) = 0;
    virtual ~IDataStore() = default;
};

// --- User Validation ---
class UserValidator {
private:
    void validateUsername(const std::string& username);
    void validateEmail(const std::string& email);
    void validatePassword(const std::string& password);
    void validateDateOfBirth(const std::string& dateOfBirth);
public:
    void validateUserData(const UserData& userData);
};

// TODO: Extract address validation into a separate AddressValidator class
class AddressValidator
{
    private:
    void validateStreet(const std::string& street);
    void  validateCity(const std::string& city);
    void validateCountry(const std::string& country);
    void validatePostalCode(const std::string& postalCode);
    public:
    void validateAddress(const UserData::Address& address);
};
// TODO: - private methods: validateStreet, validateCity, validateCountry, validatePostalCode
// TODO: - public method: validateAddress(const UserData::Address& address)
class DataNormalizer
{
    private:
    
    std::string trim(const std::string& s);
    std::string to_lower(const std::string& s);
    std::string to_upper(const std::string& s);
    public:
    UserData NormalizeUserData(const UserData& userData);
};

// TODO: Extract data normalization into a separate DataNormalizer class
// TODO: Create DataNormalizer class with:
// TODO: - private helper methods: trim, to_lower, to_upper
// TODO: - public method: NormalizeUserData(const UserData& userData) that returns UserData

// --- Inline Data Normalization (to be refactored) ---
class UserRegistrationService {
private:
    IDataStore* dataStore;
public:
    UserRegistrationService(IDataStore* dataStore);
    RegistrationResponse processUserRegistration(const UserData& userData);
};

#endif // MAIN_HPP