#include <mega32.h>
#include <delay.h>
#include <alcd.h>
#include <string.h>  // Include string library for strcmp

// Define keypad pins
#define ROW PORTD
#define COL PIND

// Define LED pin
#define LED PORTC.0

// Predefined password
char password[] = "1234";
char input[5];  // To store user input
unsigned char index = 0;

// Keypad scanning function
char keypad_scan() {
    char key = '\0';
    ROW = 0b11101111;  // Row 1 active
    if (!(COL & 0b00000001)) key = '1';
    if (!(COL & 0b00000010)) key = '2';
    if (!(COL & 0b00000100)) key = '3';
    if (!(COL & 0b00001000)) key = 'A';

    ROW = 0b11011111;  // Row 2 active
    if (!(COL & 0b00000001)) key = '4';
    if (!(COL & 0b00000010)) key = '5';
    if (!(COL & 0b00000100)) key = '6';
    if (!(COL & 0b00001000)) key = 'B';

    ROW = 0b10111111;  // Row 3 active
    if (!(COL & 0b00000001)) key = '7';
    if (!(COL & 0b00000010)) key = '8';
    if (!(COL & 0b00000100)) key = '9';
    if (!(COL & 0b00001000)) key = 'C';

    ROW = 0b01111111;  // Row 4 active
    if (!(COL & 0b00000001)) key = '*';  // Reset key
    if (!(COL & 0b00000010)) key = '0';
    if (!(COL & 0b00000100)) key = '#';  // Enter key
    if (!(COL & 0b00001000)) key = 'D';

    return key;
}

// Check entered password
void check_password() {
    input[index] = '\0';  // Null-terminate the string
    if (strcmp(input, password) == 0) {
        lcd_clear();
        lcd_puts("Access Granted!");
        delay_ms(2000);
        lcd_clear();
        lcd_puts("Enter Password:");
    } else {
        lcd_clear();
        lcd_puts("Access Denied!");
        LED = 1;  // Turn on LED
        delay_ms(2000);
        LED = 0;  // Turn off LED
        lcd_clear();
        lcd_puts("Enter Password:");
    }
    index = 0;  // Reset input index
}

// Main function
void main(void) {
    // Configure ports
    DDRD = 0xF0;  // Rows as output, columns as input
    DDRC.0 = 1;   // LED as output
    PORTC.0 = 0;  // Turn off LED

    // Initialize LCD
    lcd_init(16);
    lcd_clear();
    lcd_puts("Enter Password:");

    char key;
    while (1) {
        key = keypad_scan();
        if (key != '\0') {
            delay_ms(300);  // Debouncing delay
            if (key == '#') {  // '#' is the Enter key
                check_password();
            } else if (key == '') {  // '' is the Reset key
                lcd_clear();
                lcd_puts("Enter Password:");
                index = 0;  // Reset input index
            } else if (index < 4) {
                input[index++] = key;  // Store input
                lcd_putchar('');  // Display '' for security
            }
        }
    }
}