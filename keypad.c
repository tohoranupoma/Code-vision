#include <mega32.h>
#include <alcd.h>
#include <delay.h>

// Definitions for the keypad
#define KEYPAD_PORT PORTD
#define KEYPAD_DDR DDRD
#define KEYPAD_PIN PIND

// Definitions for LEDs and Motor
#define RED_LED1 PORTC.0
#define RED_LED2 PORTC.1
#define MOTOR_PIN1 PORTC.2
#define MOTOR_PIN2 PORTC.3
#define MOTOR_ENABLE_PIN PORTC.4 // Enable pin for L298N motor driver

// Variables
char saved_password[4] = {'1','2','3','A'}; // Default 4-character password
char input_password[4];
char temp_password[4];
unsigned char attempts = 0;
unsigned char index = 0;
unsigned char i;
char key;
// Keypad Matrix
char get_keypad_input(void) {
    KEYPAD_PORT = 0b11101111; // Scan first row
    if (!(KEYPAD_PIN & (1<<0))) return '1';
    if (!(KEYPAD_PIN & (1<<1))) return '4';
    if (!(KEYPAD_PIN & (1<<2))) return '7';
    if (!(KEYPAD_PIN & (1<<3))) return '*';

    KEYPAD_PORT = 0b11011111; // Scan second row
    if (!(KEYPAD_PIN & (1<<0))) return '2';
    if (!(KEYPAD_PIN & (1<<1))) return '5';
    if (!(KEYPAD_PIN & (1<<2))) return '8';
    if (!(KEYPAD_PIN & (1<<3))) return '0';

    KEYPAD_PORT = 0b10111111; // Scan third row
    if (!(KEYPAD_PIN & (1<<0))) return '3';
    if (!(KEYPAD_PIN & (1<<1))) return '6';
    if (!(KEYPAD_PIN & (1<<2))) return '9';
    if (!(KEYPAD_PIN & (1<<3))) return '#';
   KEYPAD_PORT = 0b01111111; // Scan third row
    if (!(KEYPAD_PIN & (1<<0))) return 'A';
    if (!(KEYPAD_PIN & (1<<1))) return 'B';
    if (!(KEYPAD_PIN & (1<<2))) return 'C';
    if (!(KEYPAD_PIN & (1<<3))) return 'D';

    return '\0'; // No key pressed
}

// Function to check the password
unsigned char check_password(void) {
    for ( i = 0; i < 4; i++) {
        if (input_password[i] != saved_password[i]) {
            return 0; // Password mismatch
        }
    }
    return 1; // Password match
}

// Function to handle password input
void input_handler(void) {
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_putsf("Enter Password:");
    index = 0;

    while (index < 4) { // Take 4 inputs
        char key = get_keypad_input();
        if (key != '\0') {
            input_password[index] = key;
            lcd_putchar('*'); // Display masked input
            index++;
            delay_ms(300); // Debounce delay
        }
    }
}

// Function to set a new password
void set_password(void) {
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_putsf("Set New Password:");
    index = 0;

    while (index < 4) { // Take 4 inputs
        char key = get_keypad_input();
        if (key != '\0') {
            temp_password[index] = key;
            lcd_putchar('*');
            index++;
            delay_ms(300); // Debounce delay
        }
    }

    for ( i = 0; i < 4; i++) {
        saved_password[i] = temp_password[i]; // Save new password
    }

    lcd_clear();
    lcd_putsf("Password Set!");
    delay_ms(1000);
}

// Function to open the vault
void open_vault(void) {
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_putsf("Access Granted!");
    
    MOTOR_ENABLE_PIN = 1; // Enable motor driver
    MOTOR_PIN1 = 1;       // Set motor direction forward
    MOTOR_PIN2 = 0;
    delay_ms(5000);       // Run motor for 5 seconds
    MOTOR_PIN1 = 0;       // Stop motor
    MOTOR_PIN2 = 0;
    MOTOR_ENABLE_PIN = 0; // Disable motor driver

    lcd_clear();
}

// Function to handle wrong attempts
void wrong_attempt(void) {
    if (attempts == 1) {
        RED_LED1 = 1;
        delay_ms(500);
        RED_LED1 = 0;
    } else if (attempts == 2) {
        RED_LED2 = 1;
        lcd_clear();
        lcd_gotoxy(0, 0);
        lcd_putsf("Wrong Password!");
        delay_ms(1000);
        RED_LED2 = 0;
    }
}

// Main function
void main(void) {
    // Configure LCD, keypad, LEDs, and motor pins
    lcd_init(16);
    KEYPAD_DDR = 0xF0; // Upper nibble output, lower nibble input
    KEYPAD_PORT = 0xFF; // Enable pull-up resistors
    DDRC = 0x1F;        // Configure PC0-PC4 as output
    PORTC = 0x00;       // Initialize outputs to LOW
    DDRA = 0xFF;        // Configure PORTA as output for LCD

    while (1) {
        lcd_clear();
        lcd_putsf("Press * to reset");
        delay_ms(2000);

         key = get_keypad_input();
        if (key == '*') {
            set_password(); // Reset password
        } else {
            input_handler(); // Enter password
            if (check_password() == 1) {
                attempts = 0; // Reset attempts
                RED_LED1 = 0;
                RED_LED2 = 0;
                open_vault();
            } else {
                attempts++;
                wrong_attempt();
                if (attempts >= 3) {
                    lcd_clear();
                    lcd_putsf("Vault Locked!");
                    MOTOR_PIN1 = 0; // Ensure motor is off
                    MOTOR_PIN2 = 0;
                    while (1); // Lock system indefinitely
                }
            }
        }
    }
}
