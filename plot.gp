set terminal pdfcairo enhanced font "Arial, 12" size 16cm, 10 cm
set output "plot.pdf"


plot "plot_data.txt" using 1:2 with linespoints pt 7 ps 0.0 title "YashaPidoras"

set ylabel "f(x)"
set xlabel "x"
set grid
unset border
set zeroaxis
set ytics axis
set xtics axis



unset output
