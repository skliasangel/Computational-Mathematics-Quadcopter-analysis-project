#include <stdio.h>
#include <math.h>

#define M 1
#define Cz 1.8504
#define Kpz 5
#define Kdz 15
#define z0 5.748
#define zdes 28.74


int main(void){
    double r1, r2, C1, C2, z, z_prime, z_double_prime, t;
    char line[100];

    r1 = (-(Kdz+Cz) + sqrt((Kdz+Cz)*(Kdz+Cz)-4*M*Kpz))/(2.0*M);
    r2 = (-(Kdz+Cz) - sqrt((Kdz+Cz)*(Kdz+Cz)-4*M*Kpz))/(2.0*M);
    
    C1 = (-r2*(z0-zdes))/(r1-r2);
    C2 = (r1*(z0-zdes))/(r1-r2);

    int i = 0;
    for(double h=0.001; i<3; h*=10, i++){
        char fileName[50];
        sprintf(fileName, "results%0.3f.csv", h);
        FILE *fd = fopen(fileName, "w");

        if (fd == NULL){
            perror("FOPEN ERROR");
            return 1;
        }
        fprintf(fd, "t,z,z_prime,z_double_prime\n");

        for(t=0; t<=30; t+=h){
            z = C1*exp(r1*t) + C2*exp(r2*t) + zdes;
            z_prime = C1*r1*exp(r1*t) + C2*r2*exp(r2*t);
            z_double_prime = C1*r1*r1*exp(r1*t) + C2*r2*r2*exp(r2*t);
            
            sprintf(line, "%.3f,%.5f,%.5f,%.5f\n", t, z, z_prime, z_double_prime);
            fprintf(fd, "%s", line);
        }
        fclose(fd);
    }

    //printf("r1: %.5f \nr2: %.5f\n", r1, r2);
    //printf("C1: %.5f \nC2: %.5f\n", C1, C2);

    return 0;
}
