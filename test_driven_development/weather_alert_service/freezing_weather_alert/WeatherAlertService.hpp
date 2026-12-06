#ifndef MAIN_HPP
#define MAIN_HPP

#include <string>

struct WeatherData {
    int Temperature;
    std::string Conditions;
};

class IWeatherService {
public:
    virtual ~IWeatherService() = default;
    virtual WeatherData GetCurrentWeather(const std::string& location) = 0;
};

class WeatherAlertService {
private:
    IWeatherService* _weatherService;

public:
    explicit WeatherAlertService(IWeatherService* weatherService);
    std::string ShouldSendAlert(const std::string& location);
};

#endif  // MAIN_HPP