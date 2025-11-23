#include <iostream>
#include <vector>

using namespace std;

int main() {
    // Set locale (optional)
    setlocale(LC_ALL, "");

    const int MAX_SIZE = 100;
    int arr[MAX_SIZE];
    int inputVal;
    int index = 0;

    cout << "=== Lab Work: Inline ASM ===\n";
    cout << "Enter array elements (integers). Enter 0 to finish:\n";

    // 1. Data input using C++ features
    while (index < MAX_SIZE - 1) {
        cout << "> ";
        cin >> inputVal;
        arr[index] = inputVal;

        if (inputVal == 0) {
            break; // Stop if 0 is entered (condition of the task)
        }
        index++;
    }
    // Ensure the array definitely ends with zero
    arr[index] = 0;

    // Ask for the number to count (identical elements search)
    int target;
    cout << "\nEnter the number to count: ";
    cin >> target;

    int count = 0; // Variable to store the result

    // 2. Assembly Insertion (Task Algorithm)
    // English comments as requested
    __asm {
        lea esi, arr; Load Effective Address of the array into ESI register
        mov ebx, target; Move the target value we are looking for into EBX
        xor ecx, ecx; Clear ECX register (will be used as the counter)

        start_loop:
        mov eax, [esi]; Move value from memory(array element) to EAX

            cmp eax, 0; Compare current element with 0 (terminator)
            je end_loop; If EAX == 0, Jump Equal to end_loop label

            cmp eax, ebx; Compare current element(EAX) with target(EBX)
            jne skip_inc; If Not Equal, jump to skip_inc label

            inc ecx; If equal, increment the counter(ECX)

            skip_inc:
        add esi, 4; Move pointer to the next integer(size of int is 4 bytes)
            jmp start_loop; Jump back to start of the loop

            end_loop :
        mov count, ecx; Store the result from ECX into C++ variable 'count'
    }

    // 3. Output results using C++ features
    cout << "\n-----------------------------------" << endl;
    cout << "Execution Result (ASM):" << endl;
    cout << "Number " << target << " appears " << count << " time(s)." << endl;
    cout << "-----------------------------------" << endl;

    return 0;
}