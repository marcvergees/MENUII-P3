# Pràctica 3 — Mètode Predictor-Corrector

Traçat numèric de la corba implícita $f(x, y, a) = 0$:

$$f(x, y, a) = (x^2 + y^2)^3 - 4x^2y^2(a^2 + 1) - \frac{a}{1000} = 0$$

mitjançant un esquema **predictor** (pas $H$ al llarg del vector tangent $\mathbf{v} = (-f_y, f_x)$ normalitzat) i **corrector** (mètode de Newton 2×2 sobre $f(x, y, a) = 0$ i la restricció circular $g(x, y) = (x - x_i)^2 + (y - y_i)^2 - H^2 = 0$).

## Fitxers

- [VergesMarc-Prac3.c](VergesMarc-Prac3.c): implementació del mètode (`f`, `fx`, `fy`, `g`, `gx`, `gy`, `predict`, `correct`, `main`).
- [Makefile](Makefile): compilació, execució i visualització.
- [plot.gp](plot.gp): script de `gnuplot` per dibuixar `out.txt`.
- [plot_all.gp](plot_all.gp): script de `gnuplot` per dibuixar `out_1.txt` … `out_5.txt` junts.

## Ús

```zsh
make            # Compila VergesMarc-Prac3.c -> prac3
make run A=1    # Executa ./prac3 1 i genera out.txt
make plot A=1   # Executa i mostra la gràfica amb gnuplot
make run_all    # Executa per a = 1..5 i guarda out_1.txt .. out_5.txt
make plot_all   # Executa run_all i dibuixa totes 5 corbes
make clean      # Esborra prac3, out.txt i out_*.txt
```

## Paràmetres i notes

- **Paràmetres per defecte**: `N = 10000`, `IMAX = 15`, `H = 0.01`, `TOL = 1e-10`.
- **Punt inicial** ($a > 0$): $(x_0, y_0) = \left(\left(\frac{a}{1000}\right)^{1/6},\; 0\right)$.
- Per a `a = 4` i `a = 5` amb `H = 0.01`, el mètode s'atura quan arriba al gir tancat prop dels eixos (`Error: No convergeix`); `make run_all` desa igualment la trajectòria fins al punt on s'atura perquè `make plot_all` la pugui graficar.
