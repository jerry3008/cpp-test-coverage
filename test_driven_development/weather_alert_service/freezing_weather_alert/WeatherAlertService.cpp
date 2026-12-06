#include "main.hpp"

WeatherAlertService::WeatherAlertService(IWeatherService* weatherService)
    : _weatherService(weatherService) {}

std::string WeatherAlertService::ShouldSendAlert(const std::string& location) 
{
    // TODO: Implement the logic to check the weather and return appropriate alert
    // Return a heat warning when temperature > 35
    // Return a freezing warning when temperature < 0
    
    auto result = _weatherService->GetCurrentWeather(location);
    if(result.Temperature > 35)
    {
        return "Extreme heat warning. Stay hydrated!";
    }else if (result.Temperature < 0) 
    {
         return "Freezing conditions. Watch for ice!";
    }
    
    return"";
}