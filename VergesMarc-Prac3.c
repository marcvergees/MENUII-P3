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

double gx(double x, double x_i) { return 2 * (x - x_i); }

double gy(double y, double y_i) { return 2 * (y - y_i); }

double norm(double x_k, double y_k) { return sqrt(pow(x_k, 2) + pow(y_k, 2)); }

int predict(double x_i, double y_i, double *x_i_hat, double *y_i_hat,
            double a) {
  // estem agafant el sentit +v (podíem haver agafat -v)
  double fx_i = fx(x_i, y_i, a);
  double fy_i = fy(x_i, y_i, a);
  double norm_tangent = norm(fx_i, fy_i);
  if (norm_tangent < TOL) {
    fprintf(stderr, "Error: Norma del tangent propera a zero\n");
    return -1;
  }
  *x_i_hat = x_i - H * fy_i / norm_tangent;
  *y_i_hat = y_i + H * fx_i / norm_tangent;
  return 0;
}

double dot(double ax, double ay, double bx, double by) {
  return ax * bx + ay * by;
}

// Newton Method
int correct(double *x_i, double *y_i, double x_0, double y_0, double a) {
  double x_k, y_k, x_k1 = x_0, y_k1 = y_0;
  int iter = 0;
  do {
    x_k = x_k1;
    y_k = y_k1;
    double fk = f(x_k, y_k, a), gk = g(x_k, y_k, *x_i, *y_i);
    double fxk = fx(x_k, y_k, a), fyk = fy(x_k, y_k, a);
    double gxk = gx(x_k, *x_i), gyk = gy(y_k, *y_i);
    double det = fxk * gyk - fyk * gxk;
    if (fabs(det) < TOL) {
      fprintf(stderr, "Error: Determinant proper a zero\n");
      return -1;
    }
    x_k1 = x_k - (gyk * fk - fyk * gk) / det;
    y_k1 = y_k - (fxk * gk - gxk * fk) / det;
    iter++;
  } while (iter < IMAX && norm(x_k1 - x_k, y_k1 - y_k) > TOL);

  if (norm(x_k1 - x_k, y_k1 - y_k) > TOL) {
    fprintf(stderr, "Error: No convergeix\n");
    return -1;
  }
  *x_i = x_k1;
  *y_i = y_k1;
  return 0;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Error: Ús: %s <a>\n", argv[0]);
    return 1;
  }
  char *endptr;
  double a = strtod(argv[1], &endptr);
  if (argv[1][0] == '\0' || *endptr != '\0' || a <= 0) {
    fprintf(stderr, "Error: 'a' ha de ser un nombre positiu\n");
    return 1;
  }

  FILE *out = fopen("out.txt", "w");
  if (out == NULL) {
    fprintf(stderr, "Error: No s'ha pogut obrir el fitxer out.txt\n");
    return 1;
  }

  double x_i = pow(a / 1000.0, 1.0 / 6.0), y_i = 0.0;
  double x_i_hat, y_i_hat;
  double v_i_x = 0, v_i_y = 0, v_i1_x, v_i1_y, dot_product;
  int status = 0;

  for (int i = 0; i < N; i++) {
    fprintf(out, "%.10f %.10f\n", x_i, y_i);
    v_i1_x = -fy(x_i, y_i, a);
    v_i1_y = fx(x_i, y_i, a);
    if (i > 0) {
      dot_product = dot(v_i_x, v_i_y, v_i1_x, v_i1_y);
      if (dot_product < 0) {
        fprintf(stderr, "Error : el vector tangent canvia de sentit \n");
      }
    }
    v_i_x = v_i1_x;
    v_i_y = v_i1_y;
    if (predict(x_i, y_i, &x_i_hat, &y_i_hat, a) != 0 ||
        correct(&x_i, &y_i, x_i_hat, y_i_hat, a) != 0) {
      status = 1;
      break;
    }
  }

  fclose(out);
  return status;
}