#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define N 10000
#define IMAX 15
#define H 0.01
#define TOL 1e-10

double f(double x, double y, double a) {
  return pow(pow(x, 2) + pow(y, 2), 3) -
         4 * pow(x, 2) * pow(y, 2) * (pow(a, 2) + 1) - a / 1000.0;
}

double fx(double x, double y, double a) {
  return 6 * x * pow(pow(x, 2) + pow(y, 2), 2) -
         8 * x * pow(y, 2) * (pow(a, 2) + 1);
}

double fy(double x, double y, double a) {
  return 6 * y * pow(pow(x, 2) + pow(y, 2), 2) -
         8 * pow(x, 2) * y * (pow(a, 2) + 1);
}

double g(double x, double y, double x_i, double y_i) {
  return pow(x - x_i, 2) + pow(y - y_i, 2) - pow(H, 2);
}

double gx(double x, double y, double x_i, double y_i) { return 2 * (x - x_i); }

double gy(double x, double y, double x_i, double y_i) { return 2 * (y - y_i); }

void predict(double x_i, double y_i, double *x_i_hat, double *y_i_hat,
             double a) {
  // estem agafant el sentit +v (podíem haver agafat -v)
  *x_i_hat = x_i + H * fx(x_i, y_i, a);
  *y_i_hat = y_i + H * fy(x_i, y_i, a);
}

double norm(double x_k, double y_k) { return sqrt(pow(x_k, 2) + pow(y_k, 2)); }

// Newton Method
void correct(double *x_i, double *y_i, double x_0, double y_0, double a) {
  double x_k, y_k, x_k1 = 0, y_k1 = 0;
  x_k = x_0;
  y_k = y_0;
  for (int iter = 0; iter < IMAX; iter++) {
    if (norm(x_k1 - x_k, y_k1 - y_k) < TOL) {
      fprintf(stdout, "Convergeix a la iteració: %d\n", iter);
    } else {
      if (iter + 1 == IMAX) {
        fprintf(stdout, "No convergeix");
      }
      x_k1 = x_k - (gy(x_k, y_k, *x_i, *y_i) * f(x_k, y_k, a) -
                    fy(x_k, y_k, a) * g(x_k, y_k, *x_i, *y_i)) /
                       (fx(x_k, y_k, a) * gy(x_k, y_k, *x_i, *y_i) -
                        fy(x_k, y_k, a) * gx(x_k, y_k, *x_i, *y_i));
      y_k1 = y_k - (fx(x_k, y_k, a) * g(x_k, y_k, *x_i, *y_i) -
                    gx(x_k, y_k, *x_i, *y_i) * f(x_k, y_k, a)) /
                       (fx(x_k, y_k, a) * gy(x_k, y_k, *x_i, *y_i) -
                        fy(x_k, y_k, a) * gx(x_k, y_k, *x_i, *y_i));
    }
  }
  *x_i = x_k1;
  *y_i = y_k1;
}

int main(int argc, char *argv[]) {
  double x_i, y_i;
  double x_i_hat, y_i_hat;
  double a;

  for (int i = 0; i < N; i++) {
    predict(x_i, y_i, &x_i_hat, &y_i_hat, a);
    correct(&x_i, &y_i, x_i_hat, y_i_hat, a);
  }
}