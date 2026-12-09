set title "Corba f(x, y, a) = 0"
set xlabel "x"
set ylabel "y"
set size ratio -1
set grid
plot "out.txt" using 1:2 with linespoints pt 7 ps 0.3 title "Trajectòria (x_i, y_i)"
pause -1 "Prem Enter per tancar..."
