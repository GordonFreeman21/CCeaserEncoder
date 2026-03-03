#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT 1000

// Function prototypes
void encryptCaesar(char *text, int key);
void decryptCaesar(char *text, int key);
void bruteForce(char *text);
void clearInputBuffer();
void printMenu();
char* getString(char *prompt);

// Encrypt text using Caesar cipher
void encryptCaesar(char *text, int key) {
    // Normalize key to 0-25 range
    key = key % 26;
    if (key < 0) key += 26;
    
    for (int i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {
            if (isupper(text[i])) {
                // Uppercase letters (A-Z)
                text[i] = ((text[i] - 'A' + key) % 26) + 'A';
            } else {
                // Lowercase letters (a-z)
                text[i] = ((text[i] - 'a' + key) % 26) + 'a';
            }
        }
        // Non-alphabetic characters remain unchanged
    }
}

// Decrypt text using Caesar cipher
void decryptCaesar(char *text, int key) {
    // Decryption is encryption with negative key
    encryptCaesar(text, -key);
}

// Brute force - try all 26 possible keys
void bruteForce(char *text) {
    char temp[MAX_TEXT];
    
    printf("\n=== BRUTE FORCE ATTACK - All Possible Decryptions ===\n\n");
    
    for (int key = 0; key < 26; key++) {
        strcpy(temp, text);
        decryptCaesar(temp, key);
        printf("Key %2d: %s\n", key, temp);
    }
}

// Clear input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Print menu
void printMenu() {
    printf("\n==========================================\n");
    printf("|      CAESAR CIPHER TOOL v1.0          |\n");
    printf("==========================================\n");
    printf("  1. Encrypt text\n");
    printf("  2. Decrypt text\n");
    printf("  3. Brute force (try all keys)\n");
    printf("  4. Exit\n");
    printf("------------------------------------------\n");
    printf("Choose an option: ");
}

// Get string input
char* getString(char *prompt) {
    static char buffer[MAX_TEXT];
    printf("%s", prompt);
    fgets(buffer, MAX_TEXT, stdin);
    
    // Remove trailing newline
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len-1] == '\n') {
        buffer[len-1] = '\0';
    }
    
    return buffer;
}

int main() {
    int choice, key;
    char text[MAX_TEXT];
    char *input;
    
    printf("\nWelcome to Caesar Cipher Tool!\n");
    
    while (1) {
        printMenu();
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("\nInvalid input! Please enter a number.\n");
            continue;
        }
        clearInputBuffer();
        
        switch (choice) {
            case 1: // Encrypt
                input = getString("\nEnter text to encrypt: ");
                strcpy(text, input);
                
                printf("Enter shift key (1-25): ");
                if (scanf("%d", &key) != 1) {
                    clearInputBuffer();
                    printf("Invalid key!\n");
                    break;
                }
                clearInputBuffer();
                
                encryptCaesar(text, key);
                printf("\nEncrypted text: %s\n", text);
                break;
                
            case 2: // Decrypt
                input = getString("\nEnter text to decrypt: ");
                strcpy(text, input);
                
                printf("Enter shift key (1-25): ");
                if (scanf("%d", &key) != 1) {
                    clearInputBuffer();
                    printf("Invalid key!\n");
                    break;
                }
                clearInputBuffer();
                
                decryptCaesar(text, key);
                printf("\nDecrypted text: %s\n", text);
                break;
                
            case 3: // Brute force
                input = getString("\nEnter encrypted text: ");
                strcpy(text, input);
                
                bruteForce(text);
                break;
                
            case 4: // Exit
                printf("\nGoodbye!\n\n");
                return 0;
                
            default:
                printf("\nInvalid option! Please choose 1-4.\n");
        }
    }
    
    return 0;
}