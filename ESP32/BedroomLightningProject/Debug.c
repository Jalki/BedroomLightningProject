//This debugger is used to print the values of variables and the flow of the program to the serial monitor for debugging purposes.
//It is done in C rather than C++ to avoid name mangling issues when linking with the ESP-IDF framework.

// Include necessary headers
#include <stdio.h>
#include <stdbool.h>

// Function to print debug information
void debug_print(const char* message) {
    printf("[DEBUG]: %s\n", message);
}

// Function to print the value of an integer variable
void debug_print_int(const char* var_name, int value) {
    printf("[DEBUG]: %s = %d\n", var_name, value);
}

// Function to print the value of a float variable
void debug_print_float(const char* var_name, float value) {
    printf("[DEBUG]: %s = %f\n", var_name, value);
}

// Function to print the value of a string variable
void debug_print_string(const char* var_name, const char* value) {
    printf("[DEBUG]: %s = %s\n", var_name, value);
}

// Function to print the value of a boolean variable
void debug_print_bool(const char* var_name, bool value) {
    printf("[DEBUG]: %s = %s\n", var_name, value ? "true" : "false");
}   

// Function to print the flow of the program
void debug_print_flow(const char* function_name) {
    printf("[DEBUG]: Entering function: %s\n", function_name);
}   

// Function to print the flow of the program when exiting a function
void debug_print_exit(const char* function_name) {  
    printf("[DEBUG]: Exiting function: %s\n", function_name);
}

// Example usage of the debug functions
void example_function() {
    debug_print_flow(__func__); // Print entering function

    int example_int = 42;
    float example_float = 3.14f;
    const char* example_string = "Hello, ESP32!";
    bool example_bool = true;

    debug_print_int("example_int", example_int);
    debug_print_float("example_float", example_float);
    debug_print_string("example_string", example_string);
    debug_print_bool("example_bool", example_bool);

    debug_print_exit(__func__); // Print exiting function
}

