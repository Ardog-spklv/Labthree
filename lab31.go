package main

import (
	"fmt"
	"math"
)

func f(x float64) float64 {
	switch {
	case x >= -5 && x <= -3:
		return -0.5*math.Pow(x+3, 2) + 2
	case x >= -3 && x <= -1:
		return -x - 1
	case x >= -2 && x <= -1:
		return math.Sqrt(1 - math.Pow(x+2, 2))
	case x >= -1 && x <= 1:
		return -0.5*x - 0.5
	case x >= 1 && x <= 2:
		return -2 + math.Sqrt(1-math.Pow(x-1, 2))
	case x >= 2 && x <= 3:
		return -x
	case x >= 3 && x <= 5:
		return 0.5*math.Pow(x-3, 2) - 3
	default:
		return math.NaN()
	}
}

func main() {
	xStart := -5.0
	xEnd := 5.0
	step := 0.2

	fmt.Println("┌────────────┬────────────┐")
	fmt.Println("│     x      │     y      │")
	fmt.Println("├────────────┼────────────┤")

	for x := xStart; x <= xEnd+1e-9; x += step {
		y := f(x)
		if math.IsNaN(y) {
			fmt.Printf("│ %10.4f │ %10s │\n", x, "не опр")
		} else {
			fmt.Printf("│ %10.4f │ %10.4f │\n", x, y)
		}
	}

	fmt.Println("└────────────┴────────────┘")
}
