/* What a Windows build linked without the Visual C++ runtime needs from it, program start first. */
extern int main(int, char **, char **);
extern int _configure_narrow_argv(int), _initialize_narrow_environment(void);
extern int *__p___argc(void);
extern char ***__p___argv(void), ***__p__environ(void);
extern int _set_fmode(int), _configthreadlocale(int);
extern __declspec(noreturn) void exit(int);

int _fltused = 0x9875;

/* The thread-local storage directory the loader reads. */
unsigned long _tls_index = 0;
#pragma section(".tls", long, read, write)
#pragma section(".tls$ZZZ", long, read, write)
#pragma section(".CRT$XLA", long, read)
#pragma section(".CRT$XLZ", long, read)
#pragma section(".rdata$T", long, read)
__declspec(allocate(".tls")) char _tls_start = 0;
__declspec(allocate(".tls$ZZZ")) char _tls_end = 0;
__declspec(allocate(".CRT$XLA")) void *const __xl_a = 0;
__declspec(allocate(".CRT$XLZ")) void *const __xl_z = 0;
struct tls_dir { void *start, *end; unsigned long *index; void *const *callbacks; unsigned long zero, flags; };
__declspec(allocate(".rdata$T")) const struct tls_dir _tls_used = {&_tls_start, &_tls_end, &_tls_index, &__xl_a + 1, 0, 0};

void mainCRTStartup(void) {
    _configure_narrow_argv(1);
    _initialize_narrow_environment();
    _set_fmode(0x8000);
    exit(main(*__p___argc(), *__p___argv(), *__p__environ()));
}

/* Loads a library at the first call to one of its functions, for those linked with /delayload. */
struct delay { unsigned long flags, name, module, slots, names, bound, unload, time; };
extern char __ImageBase;
__declspec(dllimport) void *LoadLibraryA(const char *);
__declspec(dllimport) void *GetProcAddress(void *, const char *);
void *__delayLoadHelper2(const struct delay *d, void **slot) {
    char *base = &__ImageBase;
    unsigned long long name = ((unsigned long long *)(base + d->names))[slot - (void **)(base + d->slots)];
    return *slot = GetProcAddress(LoadLibraryA(base + d->name), base + name + 2);
}

/* Touches each page of a large stack frame in order, so the guard page can grow the stack. rax holds
   the frame size and every register is kept. */
__asm__(".globl __chkstk\n.globl ___chkstk_ms\n__chkstk:\n___chkstk_ms:\n"
        "pushq %rcx\npushq %rax\nleaq 24(%rsp), %rcx\n"
        "1: cmpq $4096, %rax\njb 2f\nsubq $4096, %rcx\ntestb %cl, (%rcx)\nsubq $4096, %rax\njmp 1b\n"
        "2: subq %rax, %rcx\ntestb %cl, (%rcx)\npopq %rax\npopq %rcx\nretq\n");
