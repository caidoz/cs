// Deliberate disposable debugger self-test, never a game crash finding.
#include <windows.h>
#include <stdexcept>
int main(){SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);Sleep(3000);throw std::runtime_error("isolated QA exception capture self-test");}
