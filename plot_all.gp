set title "Corbes f(x, y, a) = 0 per a = 1..5"
set xlabel "x"
set ylabel "y"
set size ratio -1
set grid
plot for [a=1:5] sprintf("out_%d.txt", a) using 1:2 with linespoints pt 7 ps 0.25 title sprintf("a = %d", a)
pause -1 "Prem Enter per tancar..."
