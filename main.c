//ΑΜ: 5748 - 5699 - 5685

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
        sprintf(fileName, "results_%0.3f.csv", h);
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
    /*
    Graphs are generated using the following script, utilizing the CSV files produced by the preceding code.
    */
    /*
    FILE *gp = popen("gnuplot -persistent", "w");

    if (gp == NULL) {
        perror("GNUPLOT ERROR");
        return 1;
    }
    

    fprintf(gp, "set terminal pngcairo\n");
    fprintf(gp, "set datafile separator ','\n");
    fprintf(gp, "set pointsize 0.2\n");

    //Height
    fprintf(gp, "set output 'Height.png'\n");

    fprintf(gp, "set title 'Height z(t)'\n");
    fprintf(gp, "set xlabel 'Time (s)'\n");
    fprintf(gp, "set ylabel 'Height (m)'\n");
    
    fprintf(gp, "plot "
    "'results_0.001.csv' using 1:2 with points title 'h=0.001', "
    "'results_0.010.csv' using 1:2 with points title 'h=0.01', "
    "'results_0.100.csv' using 1:2 with points title 'h=0.1'\n");

    fprintf(gp, "unset output\n");

    //Velocity
    fprintf(gp, "set output 'Velocity.png'\n");

    fprintf(gp, "set title 'Velocity z_prime(t)'\n");
    fprintf(gp, "set xlabel 'Time (s)'\n");
    fprintf(gp, "set ylabel 'Velocity (m/s)'\n");

    fprintf(gp, "plot "
    "'results_0.001.csv' using 1:3 with points title 'h=0.001', "
    "'results_0.010.csv' using 1:3 with points title 'h=0.01', "
    "'results_0.100.csv' using 1:3 with points title 'h=0.1'\n");

    fprintf(gp, "unset output\n");

    //Acceleration
    fprintf(gp, "set output 'Acceleration.png'\n");

    fprintf(gp, "set title 'Acceleration z_double_prime(t)'\n");
    fprintf(gp, "set xlabel 'Time (s)'\n");
    fprintf(gp, "set ylabel 'Acceleration (m/s^2)'\n");

    fprintf(gp, "plot "
    "'results_0.001.csv' using 1:4 with points title 'h=0.001', "
    "'results_0.010.csv' using 1:4 with points title 'h=0.01', "
    "'results_0.100.csv' using 1:4 with points title 'h=0.1'\n");

    fprintf(gp, "unset output\n");

    fflush(gp);
    pclose(gp);
    */

    return 0;
}
