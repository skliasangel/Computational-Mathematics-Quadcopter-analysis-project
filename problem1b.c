//AM: 5748 - 5699 - 5685

#include <stdio.h>
#include <math.h>
#define AM 5748
#define G 9.81
#define M 1
#define I_z 0.08
#define PSI_0 0.0
#define H 0.001
#define T_0 0.0
#define T_FINAL 30.0

int main() {
    int steps;
    double f_z, t_z, C_z, C_psi, z_0, z_1, z_2, psi_1, psi_2, t_n, z_dd, psi_dd;

    //Table 2 parameters
    f_z = M * G + AM / 1000.0;
    t_z = AM / 10000.0;
    C_z = 3 - (AM / 5000.0);
    C_psi = 5 - (AM / 5000.0);
    z_0 = AM / 1000.0;

    //Initial conditions at t = 0
    z_1 = z_0;
    z_2 = 0.0;
    psi_1 = PSI_0;
    psi_2 = 0.0;

    //Creation of the output file
    FILE *fp = fopen("problem1b_results.csv", "w");
    if(fp == NULL){
        perror("Error creating file.");
        return 1;
    }

    //Writing of the header
    fprintf(fp, "t,z,z_prime,z_double_prime,psi,psi_prime,psi_double_prime\n");

    //Steps for the Euler loop
    steps = (int)round((T_FINAL - T_0) / H);
    
    //Euler loop
    for(int n = 0; n <= steps; n++){
        z_dd = ((f_z - M * G - C_z * fabs(z_2) * z_2) / M);
        psi_dd = ((t_z - 0.5 * C_psi * fabs(psi_2) * psi_2) / I_z);
        t_n = T_0 + (n + 1) * H;

        //Writing the exact values at time t
        fprintf(fp, "%.6f,%.8f,%.8f,%.8f,%.8f,%.8f,%.8f\n", t_n, z_1, z_2, z_dd, psi_1, psi_2, psi_dd);

        if(n < steps){
            z_1 += H * z_2;
            z_2 += H * z_dd;
            psi_1 += H * psi_2;
            psi_2 += H * psi_dd;
        }
        
    }
    fclose(fp);
    printf("Computation complete. Saved %d steps to problem1b_results.csv\n", steps);

    //Pipe creation
    /*
    FILE *gp = popen("gnuplot", "w");
    if(gp == NULL){
        perror("Error opening gnuplot.");
        return 1;
    }

    fprintf(gp, "set terminal pngcairo size 1600,1000 enhanced font 'Arial,16'\n");
    fprintf(gp, "set datafile separator ','\n");
    fprintf(gp, "set grid\n");
    fprintf(gp, "set xlabel 'Χρόνος t  (s)'\n");
    fprintf(gp, "set key off\n");
    
    // z(t)
    fprintf(gp, "set output 'plot_z.png'\n");
    fprintf(gp, "set title \"Μετατόπιση τετρακοπτέρου z(t)\"\n");
    fprintf(gp, "set ylabel \"z (m)\"\n");
    fprintf(gp, "plot 'problem1b_results.csv' using 1:2 with lines lw 2\n");

    // z'(t)
    fprintf(gp, "set output 'plot_z_prime.png'\n");
    fprintf(gp, "set title \"Ταχύτητα μετατόπισης τετρακοπτέρου z'(t)\"\n");
    fprintf(gp, "set ylabel \"z' (m/s)\"\n");
    fprintf(gp, "plot 'problem1b_results.csv' using 1:3 with lines lw 2\n");

    // z''(t)
    fprintf(gp, "set output 'plot_z_double_prime.png'\n");
    fprintf(gp, "set title \"Επιτάχυνση μετατόπισης τετρακοπτέρου z''(t)\"\n");
    fprintf(gp, "set ylabel \"z'' (m/s^2)\"\n");
    fprintf(gp, "plot 'problem1b_results.csv' using 1:4 with lines lw 2\n");

    // psi(t)
    fprintf(gp, "set output 'plot_psi.png'\n");
    fprintf(gp, "set title \"Προσανατολισμός τετρακοπτέρου ψ(t)\"\n");
    fprintf(gp, "set ylabel \"ψ (rad)\"\n");
    fprintf(gp, "plot 'problem1b_results.csv' using 1:5 with lines lw 2\n");

    // psi'(t)
    fprintf(gp, "set output 'plot_psi_prime.png'\n");
    fprintf(gp, "set title \"Ταχύτητα προσανατολισμού τετρακοπτέρου ψ'(t)\"\n");
    fprintf(gp, "set ylabel \"ψ' (rad/s)\"\n");
    fprintf(gp, "plot 'problem1b_results.csv' using 1:6 with lines lw 2\n");

    // psi''(t)
    fprintf(gp, "set output 'plot_psi_double_prime.png'\n");
    fprintf(gp, "set title \"Επιτάχυνση προσανατολισμού τετρακοπτέρου ψ''(t)\"\n");
    fprintf(gp, "set ylabel \"ψ'' (rad/s^2)\"\n");
    fprintf(gp,"plot 'problem1b_results.csv' using 1:7 with lines lw 2\n");

    pclose(gp);
    printf("Saved plot images. \n");
    */

    return 0;
}
