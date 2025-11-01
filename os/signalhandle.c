#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/ucontext.h>

static volatile int *g_null_ptr = (int*)0x123;

static void segv_skip_handler(int sig, siginfo_t *info, void *ucontext_void) {
    ucontext_t *uc = (ucontext_t*)ucontext_void;

    uint64_t pc = uc->uc_mcontext->__ss.__pc;
    printf("[handler] SIGSEGV: si_addr=%p pc=%p\n",
            info->si_addr, (void*)pc);

    uc->uc_mcontext->__ss.__pc = pc + 4;   // 명령 하나 스킵
    printf("[handler] PC advanced to %p (skip one instruction)\n",
            (void*)uc->uc_mcontext->__ss.__pc);
    return;
}

int main(int argc, char **argv) {
    struct sigaction sa;
    sa.sa_sigaction = segv_skip_handler;
    sa.sa_flags = SA_SIGINFO;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGSEGV, &sa, NULL);

    printf("[main] Causing SIGSEGV (null write)...\n");

    *g_null_ptr = 123;

    printf("[main] Returned after skip. (Instruction was skipped)\n");

    printf("g_null_ptr: %p\n", (void*)g_null_ptr);
    return 0;
}