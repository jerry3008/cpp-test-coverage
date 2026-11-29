#include "main.hpp"
#include <string>

WeatherAlertService::WeatherAlertService(IWeatherService* weatherService)
    : _weatherService(weatherService) {}

std::string WeatherAlertService::ShouldSendAlert(const std::string& location)
{
    // TODO: Implement the logic to check the weather and return appropriate alert
    // TODO: Get the current weather for the given location
    // TODO: Check if the temperature is above 35 degrees
    // TODO: Return "Extreme heat warning. Stay hydrated!" if temperature > 35
    auto result = _weatherService->GetCurrentWeather(location);
    
    if(result.Temperature > 35)
    {
        return "Extreme heat warning. Stay hydrated!";
    }
    return "";
}