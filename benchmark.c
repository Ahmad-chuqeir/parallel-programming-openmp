/* Educational OpenMP implementation, reconstructed for portfolio. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <string.h>
#include <omp.h>

#define N 2000000
#define GRID 600
#define STEPS 100
#define TILE 32

static void saxpy(const double *x, double *y, int parallel) {
    #pragma omp parallel for if(parallel) schedule(static)
    for (int i=0; i<N; ++i) y[i] = 2.0*x[i]+y[i];
}
static void extrema(const double *a, double *lo, double *hi, int parallel) {
    double l=DBL_MAX, h=-DBL_MAX;
    #pragma omp parallel for if(parallel) reduction(min:l) reduction(max:h)
    for (int i=0; i<N; ++i) {
        if(a[i]<l) l=a[i];
        if(a[i]>h) h=a[i];
    }
    *lo=l; *hi=h;
}
static void init_grid(double *a) {
    memset(a,0,(size_t)GRID*GRID*sizeof(*a));
    for(int j=0;j<GRID;j++) a[j]=1.0;
}
static void update(double *a,int i,int j) {
    int k=i*GRID+j;
    a[k]=0.25*(a[k-GRID]+a[k-1]+a[k+1]+a[k+GRID]);
}
static void serial_grid(double *a) {
    for(int s=0;s<STEPS;s++)
        for(int i=1;i<GRID-1;i++)
            for(int j=1;j<GRID-1;j++) update(a,i,j);
}
static void parallel_grid(double *a) {
    const int blocks=(GRID-2+TILE-1)/TILE;
    #pragma omp parallel
    {
        for(int s=0;s<STEPS;s++) {
            for(int d=0;d<2*blocks-1;d++) {
                int first=d<blocks?0:d-blocks+1;
                int last=d<blocks?d:blocks-1;
                #pragma omp for schedule(static)
                for(int bi=first;bi<=last;bi++) {
                    int bj=d-bi;
                    int ie=1+(bi+1)*TILE, je=1+(bj+1)*TILE;
                    if(ie>GRID-1) ie=GRID-1;
                    if(je>GRID-1) je=GRID-1;
                    for(int i=1+bi*TILE;i<ie;i++)
                        for(int j=1+bj*TILE;j<je;j++) update(a,i,j);
                } /* implicit barrier before next wavefront */
            }
        }
    }
}
static int cmp(const void *a,const void *b) {
    double x=*(const double*)a,y=*(const double*)b;
    return (x>y)-(x<y);
}
static double median(double *a) { qsort(a,5,sizeof(double),cmp); return a[2]; }
static void report(const char *name,int p,double *t,double *base) {
    double sec=median(t);
    if(p==0) *base=sec;
    double speed=*base/sec;
    printf("%s,%d,%.9f,%.6f,%.6f\n",name,p,sec,speed,speed/(p?p:1));
}
int main(void) {
    double *x=malloc(N*sizeof(double)), *y=malloc(N*sizeof(double));
    double *a=malloc((size_t)GRID*GRID*sizeof(double)), *ref=malloc((size_t)GRID*GRID*sizeof(double));
    if(!x||!y||!a||!ref) {free(x);free(y);free(a);free(ref);return 1;}
    for(int i=0;i<N;i++) x[i]=(i%1001)/1000.0;
    init_grid(ref); serial_grid(ref);
    omp_set_dynamic(0);
    puts("kernel,threads,seconds,speedup,efficiency");
    double bs=0,be=0,bg=0;
    int counts[]={0,1,2,4};
    for(int k=0;k<4;k++) {
        int p=counts[k], actual=1;
        omp_set_num_threads(p?p:1);
        if(p) {
            #pragma omp parallel
            {
                #pragma omp single
                actual=omp_get_num_threads();
            }
            if(actual!=p) {fprintf(stderr,"Requested %d, received %d threads\n",p,actual); return 2;}
        }
        double ts[5],te[5],tg[5];
        for(int r=0;r<5;r++) {
            for(int i=0;i<N;i++) y[i]=1.0;
            double t=omp_get_wtime(); saxpy(x,y,p!=0); ts[r]=omp_get_wtime()-t;
            for(int i=0;i<N;i++) if(y[i]!=2.0*x[i]+1.0) return 3;
            double lo,hi;
            t=omp_get_wtime(); extrema(y,&lo,&hi,p!=0); te[r]=omp_get_wtime()-t;
            if(lo!=1.0||hi!=3.0) return 4;
            init_grid(a); t=omp_get_wtime();
            if(p) parallel_grid(a); else serial_grid(a);
            tg[r]=omp_get_wtime()-t;
            if(memcmp(a,ref,(size_t)GRID*GRID*sizeof(double))!=0) {fprintf(stderr,"Grid mismatch\n");return 5;}
        }
        report("SAXPY",p,ts,&bs); report("MinMax",p,te,&be); report("GaussSeidel",p,tg,&bg);
    }
    free(x);free(y);free(a);free(ref);
    fprintf(stderr,"All correctness checks passed.\n"); return 0;
}
