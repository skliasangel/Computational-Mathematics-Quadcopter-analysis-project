//AM: 5748 - 5699 - 5685

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define H1 0.001
#define H2 0.01
#define H3 0.1
#define AM 5748
#define M 1
#define K_PZ 5
#define K_DZ 15
#define Z_0 (AM / 1000.0)
#define Z_DES (AM / 200.0)
#define T_FINAL 30.0
#define C_Z (3.0 - (AM / 5000.0))

double f(double t, double z_1, double z_2){
    return z_2;
}

double g(double t, double z_1, double z_2){
    return (K_PZ * (Z_DES - z_1) - K_DZ * z_2 - C_Z * fabs(z_2) * z_2) / M;
}

//Creates a file and fills it with data regarding the Euler loop. 
void simulation(double h, char *filename){
    FILE *fp = fopen(filename, "w");
    if(fp == NULL){
        perror("Error creating file");
        exit(1);
    }

    int steps = (int)round(T_FINAL / h);
    double t = 0.0;
    double z_1 = Z_0;
    double z_2 = 0.0;

    for(int n = 0; n <= steps; n++){
        double z_prime = g(t,z_1,z_2);
        fprintf(fp, "%.6f %.10f %.10f %.10f\n", t, z_1, z_2, z_prime);

        if(n == steps){
            break;
        }

        double f_n = f(t,z_1,z_2);
        double g_n = z_prime;

        double z_1n = z_1 + h * f_n;
        double z_2n = z_2 + h * g_n;
        double t_next = t + h;

        double z_1n_next = z_1 + 0.5 * h * (f_n + f(t_next, z_1n, z_2n));
        double z_2n_next = z_2 + 0.5 * h * (g_n + g(t_next, z_1n, z_2n));

        z_1 = z_1n_next;
        z_2 = z_2n_next;
        t = t_next;
    }

    fclose(fp);
}

//Creates a plot with three different steps using Gnuplot, then saves it in a png file
/*
void plot_creation(char *out_png, char *title, char *ylabel, int col){
    FILE *gp = popen("gnuplot", "w");
    if(gp == NULL){
        perror("Error opening gnuplot");
        exit(1);
    }

    fprintf(gp, "set terminal pngcairo size 1200,750 enhanced font 'Arial,12'\n");
    fprintf(gp, "set output '%s'\n", out_png);
    fprintf(gp, "set title \"%s\"\n", title);
    fprintf(gp, "set xlabel 'Χρόνος t  (s)'\n");
    fprintf(gp, "set ylabel \"%s\"\n", ylabel);
    fprintf(gp, "set grid\n");
    fprintf(gp, "set key top right\n");
    fprintf(gp, 
            "plot 'data_h1.txt' using 1:%d with lines lw 2 lc rgb '#0072BD' title 'h = 0.001',"
                 "'data_h2.txt' using 1:%d with lines lw 2 dt 2 lc rgb '#D95319' title 'h = 0.01',\n", col, col);

    pclose(gp);
}
*/

int main(){
    simulation(H1, "data_h1.txt");
    simulation(H2, "data_h2.txt");
    simulation(H3, "data_h3.txt");

    //Plot code
    /*
    plot_creation("plot_1d_z.png"             , "Μετατόπιση τετρακοπτέρου z(t)"              , "z  (m)"      , 2);
    plot_creation("plot_1d_z_prime.png"       , "Ταχύτητα μετατόπισης τετρακοπτέρου z'(t)"   , "z'  (m/s)"   , 3);
    plot_creation("plot_1d_z_double_prime.png", "Επιτάχυνση μετατόπισης τετρακοπτέρου z''(t)", "z''  (m/s^2)", 4);
    */

    printf("Generated data_h{1,2}.txt and plot_1d_*.png\n");
    return 0;
}
