/* diagnostics for the parser checks; each snippet is a test_xxx case */

#if defined test_vla_incomplete_array
int X = 1;
int main(void) { int t[][X]; return 0; }

#elif defined test_vla_param_ok
/* valid: the outermost dimension of a VLA parameter may be omitted */
int f(int n, int a[][n]) { return n; }
int main(void) { return f(1, 0); }

#elif defined test_void_argument
void v(void);
int f(int, ...);
int main(void) { f(0, v()); return 0; }

#elif defined test_incomplete_struct_argument
struct I;
extern struct I i;
int f(int, ...);
int h(void) { return f(1, i); }

#elif defined test_comma_assign
int main(void) { int arr[] = { 0 }; (1, arr[0]) = 30; return arr[0]; }

#elif defined test_comma_address
int main(void) { int a = 0; int *p = &(1, a); return *p; }

#elif defined test_comma_increment
int main(void) { int a = 0; (1, a)++; return a; }

#elif defined test_atomic_to_void_pointer
/* no warning: _Atomic to void * is accepted like gcc does */
void free(void *);
void *malloc(unsigned long);
int main(void) { _Atomic(long) *x = malloc(8); free(x); return 0; }

#endif
