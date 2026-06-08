#include <stdio.h>
#include <math.h>
#include <windows.h>
#include <io.h> // Required for _write() in Windows

    char input[64] = { 0 };

    // ========================================================================
    // 3. The Final Payload (Flag Verification)
    // ========================================================================
    void ret_payload() {
        int i;
        int flag = 1; // Assume true until proven false

        int verified[] = {
          5 * 13,               // A   = 65
          2 * 55,               // n   = 110
          4 * 29,               // t   = 116
          7 * 7,                // 1   = 49
          4 * 17,               // D   = 68
          3 * 17,               // 3   = 51
          2 * 49,               // b   = 98
          9 * 13,               // u   = 117
          (int)pow(2,5) * 3 + 7,  // g   = 103
          (int)pow(2,5) * 3 + 7,  // g   = 103
          (int)pow(10,2) + 1,   // e   = 101
          2 * 57,               // r   = 114
          5 * 13,               // A   = 65
          2 * 55,               // n   = 110
          4 * 25,               // d   = 100
          5 * 13,               // A   = 65
          2 * 55,               // n   = 110
          4 * 29,               // t   = 116
          7 * 7,                // 1   = 49
          4 * 17,               // D   = 68
          7 * 7,                // 1   = 49
          5 * 23,               // s   = 115
          (int)pow(3,2) + 88,   // a   = 97
          5 * 23,               // s   = 115
          5 * 23,               // s   = 115
          3 * 17,               // 3   = 51
          (int)pow(2,5) * 3 + 13, // m   = 109
          2 * 49,               // b   = 98
          4 * 27,               // l   = 108
          (int)pow(10,2) + 1,   // e   = 101
          2 * 57,               // r   = 114
          4 * 17,               // D   = 68
          3 * 17,               // 3   = 51
          (int)pow(2,5) * 3 + 13, // m   = 109
          3 * 37                // o   = 111
        };

        // Secure Verification Loop
        int n = sizeof(verified) / sizeof(verified[0]);
        for (i = 0; i < n; i++) {
            if (input[i] != (char)verified[i]) {
                flag = 0; // Mismatch found
                break;    // Stop checking immediately
            }
        }

        // Ensure the input isn't longer than the actual flag
        if (input[n] != '\0' && input[n] != '\n' && input[n] != '\r') {
            flag = 0;
        }

        // Result Output
        if (flag == 1) {
            int correct[] = {
                9 * 11,                // c = 99
                3 * 37,                // o = 111
                2 * 57,                // r = 114
                2 * 57,                // r = 114
                (int)pow(10,2) + 1,    // e = 101
                9 * 11,                // c = 99
                4 * 29                 // t = 116
            };
            int cn = sizeof(correct) / sizeof(correct[0]);
            char cbuf[32]; // Fixed size for MSVC compatibility
            for (int j = 0; j < cn; j++) cbuf[j] = (char)correct[j];
            cbuf[cn] = '\n';
            _write(1, cbuf, cn + 1);
        }
        else {
            int wrong[] = {
                7 * 17,                // w = 119
                2 * 57,                // r = 114
                3 * 37,                // o = 111
                2 * 55,                // n = 110
                (int)pow(2,5) * 3 + 7    // g = 103
            };
            int wn = sizeof(wrong) / sizeof(wrong[0]);
            char wbuf[32];
            for (int j = 0; j < wn; j++) wbuf[j] = (char)wrong[j];
            wbuf[wn] = '\n';
            _write(1, wbuf, wn + 1);
        }
        ExitProcess(0);
    }

    // ========================================================================
    // 2. Return Pointer Abuse (Pivots to Payload)
    // ========================================================================
    __declspec(naked) void ret_abuse_demo() {
        __asm {
            // Opaque predicate trick
            xor eax, eax
            jz opaque_predicates
            __emit 0xE8             // Junk byte

            opaque_predicates:
            push offset ret_payload // Push target function address
                ret                     // Pop into EIP and jump
        }
    }

    // ========================================================================
    // 1. SEH Payload (Pivots to Return Pointer Abuse)
    // ========================================================================
    __declspec(naked) void seh_payload() {
        __asm {
            // Opaque predicate trick
            xor eax, eax
            jz opaque_predicates
            __emit 0xE8             // Junk byte

            opaque_predicates:
            jmp ret_abuse_demo      // Safely pivot to the next technique
            mov edx, dword ptr[esi + eax * 4]
            call edx
            ret
        }
    }

    // ========================================================================
    // MAIN ROUTINE
    // ========================================================================
    int main() {
        int i, n;

        // Display: "Enter Flag: " 
        char msg[] = {
            (char)(23 * 3),              // E = 69
            (char)(11 * 10),             // n = 110
            (char)(58 * 2),              // t = 116
            (char)(pow(10, 2) + 1),      // e = 101
            (char)(57 * 2),              // r = 114
            (char)(pow(2, 5)),           // space = 32
            (char)(35 * 2),              // F = 70
            (char)(54 * 2),              // l = 108
            (char)(pow(9, 2) + 16),      // a = 97
            (char)(pow(10, 2) + 3),      // g = 103
            (char)(29 * 2),              // : = 58
            (char)(pow(2, 5)),           // space = 32
            '\0'
        };

        for (i = 0; msg[i]; i++) {
            putchar(msg[i]);
        }

        // Input: Read string properly, max 63 chars to prevent buffer overflow
        scanf_s("%63s", input, 64);

        // SEH manipulation - Install the malicious handler
        __asm {
            push offset seh_payload
            push dword ptr fs : [0]
            mov fs : [0] , esp
        }

        // Hardware Exception Trigger (Divide by Zero via 'b=0')
        // The OS catches this and routes directly to seh_payload
        // Hardware Exception Trigger (Integer Divide by Zero)
        // input[1] - input[1] will ALWAYS equal 0 at runtime, no matter what they type.
        if (((sizeof(input) * sizeof(input)) * (input[0] * 99)) / (input[1] * (input[1] - input[1])) >= 32) {

            // --- DECOY BLOCK (Dead Code, never executes) ---
            __asm {
                xor eax, eax
                jz opaque_predicates1
                __emit 0xE8
                opaque_predicates1:
            }

            char data[] = { 'T', 'u', 'n', 'g', '_', 'T', 'u', 'n', 'g', '_', 'S', 'a', 'h', 'u', 'r', '_' };
            for (i = 0; i < 16; i++) {
                input[i] = data[i]; // Actually assigns data to mislead static analysis
            }

            int ascii[] = {
               84, 104, 101, 32,  // T h e ' '
               70, 76, 65, 71,    // F L A G
               32, 105, 115, 32,  // ' ' i s ' '
               58, 32,            // : ' '
               76, 79, 76, 95,    // L O L _
               84, 104, 105, 115, // T h i s
               95, 105, 115, 95,  // _ i s _
               110, 111, 116, 95, // n o t _
               116, 104, 101, 95, // t h e _
               70, 76, 65, 71     // F L A G
            };

            n = sizeof(ascii) / sizeof(ascii[0]);
            for (int j = 0; j < n; j++) {
                putchar((char)ascii[j]);
            }
            putchar('\n');
        }
        else {
            __asm {
                xor eax, eax
                jnz opaque_predicates2
                jz opaque_predicates2
                __emit 0xE8

                opaque_predicates2:
                    __emit 0xE8
                    __emit 0x90
                    __emit 0xCC
            }
        }

        ExitProcess(0);
    }