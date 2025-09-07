void cdecl far fpini();						/* floating point initialization */
int cdecl far fpsp();						/* returns fpsp for debug */
int cdecl far fperr();						/* returns fperr for debug */

void cdecl far sfix(float *,int *);			/* single precision routines */
void cdecl far sint(float *,int *);
void cdecl far aint(float *,float *);
void cdecl far sfloat(int *,float *);
void cdecl far ssqrt(float *,float *);
void cdecl far ssin(float *,float *);
void cdecl far scos(float *,float *);
void cdecl far stan(float *,float *);
void cdecl far satan(float *,float *);
void cdecl far sexp(float *,float *);
void cdecl far ftoi(float *,int *,float *);
void cdecl far slog(float *,float *);
void cdecl far slog10(float *,float *);
void cdecl far ascbin(char *,float *);
void cdecl far binasc(float *,char *);

void cdecl far single(double *,float *);	/* precision conversion routines */
void cdecl far ddouble(float *,double *);

void cdecl far dfix(double *,long *);		/* double precision routines */
void cdecl far dint(double *,long *);
void cdecl far dfloat(long *,double *);
void cdecl far dtoi(double *,int *,double *);

int	cdecl far	abs(int);					/* math.h replacement routines */
double cdecl far acos(double);
double cdecl far asin(double);
double cdecl far atan(double);
double cdecl far atan2(double,double);
double cdecl far atof(const char *);
struct	complex	{
					double x,y;				/* real and imaginary parts */
				};
double cdecl far cabs(struct complex);
double cdecl far ceil(double);
double cdecl far cos(double);
double cdecl far cosh(double);
double cdecl far exp(double);
double cdecl far fabs(double);
double cdecl far floor(double);
double cdecl far fmod(double,double);
double cdecl far frexp(double,int *);
double cdecl far hypot(double,double);
long cdecl far labs(long);
double cdecl far ldexp(double,int);
double cdecl far elog(double);
double cdecl far log10(double);
double cdecl far modf(double,double *);
double cdecl far pow(double,double);
double cdecl far sin(double);
double cdecl far sinh(double);
double cdecl far sqrt(double);
double cdecl far tan(double);
double cdecl far tanh(double);
