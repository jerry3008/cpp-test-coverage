#include <gtest/gtest.h>
#include "../src/main.hpp"

class WeatherServiceStub : public IWeatherService {
private:
    int _temperature = 20;
    std::string _conditions = "sunny";

public:
    void SetWeather(int temperature, const std::string& conditions) {
        _temperature = temperature;
        _conditions = conditions;
    }

    WeatherData GetCurrentWeather(const std::string& location) override {
        return WeatherData{_temperature, _conditions};
    }
};

class WeatherAlertServiceTests : public ::testing::Test {
protected:
    WeatherServiceStub weatherService;
    WeatherAlertService alertService{&weatherService};

    WeatherAlertServiceTests() = default;
    ~WeatherAlertServiceTests() override = default;
};

TEST_F(WeatherAlertServiceTests, ShouldReturnHeatWarningWhenTemperatureIsAbove35) {
    // Arrange
    weatherService.SetWeather(36, "sunny");

    // Act
    std::string alert = alertService.ShouldSendAlert("London");

    // Assert
    EXPECT_EQ("Extreme heat warning. Stay hydrated!", alert);
}

TEST_F(WeatherAlertServiceTests, ShouldReturnFreezingWarningWhenTemperatureIsBelow0) 
{
    // Arrange
    // TODO: simulate the weather of -2 and clear

    // Act
    // TODO: Get the alert for London

    // Assert
    // TODO: Verify the alert is "Freezing conditions. Watch for ice!"
    // Arrange
    weatherService.SetWeather(-2, "clear");

    // Act
    std::string alert = alertService.ShouldSendAlert("London");

    // Assert
    EXPECT_EQ("Freezing conditions. Watch for ice!", alert);
    
    
    
}
