#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

class TemperatureConverter {
private:
    // Conversion functions
    double celsiusToFahrenheit(double celsius) {
        return (celsius * 9.0/5.0) + 32.0;
    }
    
    double celsiusToKelvin(double celsius) {
        return celsius + 273.15;
    }
    
    double fahrenheitToCelsius(double fahrenheit) {
        return (fahrenheit - 32.0) * 5.0/9.0;
    }
    
    double fahrenheitToKelvin(double fahrenheit) {
        return celsiusToKelvin(fahrenheitToCelsius(fahrenheit));
    }
    
    double kelvinToCelsius(double kelvin) {
        return kelvin - 273.15;
    }
    
    double kelvinToFahrenheit(double kelvin) {
        return celsiusToFahrenheit(kelvinToCelsius(kelvin));
    }
    
    bool isValidTemperature(double temp, char scale) {
        switch(scale) {
            case 'C': case 'c':
                return temp >= -273.15; // Absolute zero in Celsius
            case 'F': case 'f':
                return temp >= -459.67; // Absolute zero in Fahrenheit
            case 'K': case 'k':
                return temp >= 0.0; // Absolute zero in Kelvin
            default:
                return false;
        }
    }
    
public:
    void displayMenu() {
        cout << "\n========== Temperature Converter ==========\n";
        cout << "1. Celsius to Fahrenheit\n";
        cout << "2. Celsius to Kelvin\n";
        cout << "3. Fahrenheit to Celsius\n";
        cout << "4. Fahrenheit to Kelvin\n";
        cout << "5. Kelvin to Celsius\n";
        cout << "6. Kelvin to Fahrenheit\n";
        cout << "7. Convert All (from one scale to others)\n";
        cout << "8. Exit\n";
        cout << "==========================================\n";
        cout << "Enter your choice (1-8): ";
    }
    
    void convertAll(double temp, char fromScale) {
        cout << fixed << setprecision(2);
        cout << "\n--- Conversion Results ---\n";
        
        switch(fromScale) {
            case 'C': case 'c':
                cout << temp << "°C = " << celsiusToFahrenheit(temp) << "°F\n";
                cout << temp << "°C = " << celsiusToKelvin(temp) << " K\n";
                break;
            case 'F': case 'f':
                cout << temp << "°F = " << fahrenheitToCelsius(temp) << "°C\n";
                cout << temp << "°F = " << fahrenheitToKelvin(temp) << " K\n";
                break;
            case 'K': case 'k':
                cout << temp << " K = " << kelvinToCelsius(temp) << "°C\n";
                cout << temp << " K = " << kelvinToFahrenheit(temp) << "°F\n";
                break;
        }
    }
    
    void performConversion(int choice) {
        double temperature, result;
        char fromScale, toScale;
        
        cout << "Enter temperature value: ";
        cin >> temperature;
        
        switch(choice) {
            case 1:
                fromScale = 'C'; toScale = 'F';
                if(!isValidTemperature(temperature, fromScale)) {
                    cout << "Error: Temperature below absolute zero!\n";
                    return;
                }
                result = celsiusToFahrenheit(temperature);
                break;
            case 2:
                fromScale = 'C'; toScale = 'K';
                if(!isValidTemperature(temperature, fromScale)) {
                    cout << "Error: Temperature below absolute zero!\n";
                    return;
                }
                result = celsiusToKelvin(temperature);
                break;
            case 3:
                fromScale = 'F'; toScale = 'C';
                if(!isValidTemperature(temperature, fromScale)) {
                    cout << "Error: Temperature below absolute zero!\n";
                    return;
                }
                result = fahrenheitToCelsius(temperature);
                break;
            case 4:
                fromScale = 'F'; toScale = 'K';
                if(!isValidTemperature(temperature, fromScale)) {
                    cout << "Error: Temperature below absolute zero!\n";
                    return;
                }
                result = fahrenheitToKelvin(temperature);
                break;
            case 5:
                fromScale = 'K'; toScale = 'C';
                if(!isValidTemperature(temperature, fromScale)) {
                    cout << "Error: Temperature below absolute zero!\n";
                    return;
                }
                result = kelvinToCelsius(temperature);
                break;
            case 6:
                fromScale = 'K'; toScale = 'F';
                if(!isValidTemperature(temperature, fromScale)) {
                    cout << "Error: Temperature below absolute zero!\n";
                    return;
                }
                result = kelvinToFahrenheit(temperature);
                break;
            case 7:
                cout << "Enter scale (C for Celsius, F for Fahrenheit, K for Kelvin): ";
                cin >> fromScale;
                if(!isValidTemperature(temperature, fromScale)) {
                    cout << "Error: Temperature below absolute zero!\n";
                    return;
                }
                convertAll(temperature, fromScale);
                return;
            default:
                cout << "Invalid choice!\n";
                return;
        }
        
        // Display result for single conversions
        cout << fixed << setprecision(2);
        cout << "\nResult: " << temperature;
        
        if(fromScale == 'C') cout << "°C";
        else if(fromScale == 'F') cout << "°F";
        else cout << " K";
        
        cout << " = " << result;
        
        if(toScale == 'C') cout << "°C\n";
        else if(toScale == 'F') cout << "°F\n";
        else cout << " K\n";
    }
    
    void run() {
        int choice;
        
        cout << "Welcome to the Temperature Converter!\n";
        cout << "This program converts between Celsius, Fahrenheit, and Kelvin.\n";
        
        do {
            displayMenu();
            cin >> choice;
            
            if(choice >= 1 && choice <= 7) {
                performConversion(choice);
            } else if(choice == 8) {
                cout << "\nThank you for using the Temperature Converter!\n";
                break;
            } else {
                cout << "Invalid choice! Please enter a number between 1 and 8.\n";
            }
            
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
            
        } while(choice != 8);
    }
};

int main() {
    TemperatureConverter converter;
    converter.run();
    return 0;
}