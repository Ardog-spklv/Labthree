package main

import (
	"fmt"
)

// binpow - быстрое возведение в степень (целочисленное)
func binpow(base int64, exp int) int64 {
	result := int64(1)
	for i := 0; i < exp; i++ {
		result *= base
	}
	return result
}

// gcd - наибольший общий делитель (алгоритм Евклида)
func gcd(a, b int64) int64 {
	a = abs(a)
	b = abs(b)
	for b != 0 {
		a, b = b, a%b
	}
	return a
}

// abs - абсолютное значение для int64
func abs(x int64) int64 {
	if x < 0 {
		return -x
	}
	return x
}

func main() {
	var a, b int
	fmt.Scan(&a, &b)

	// Если b == 1, ряд расходится
	if b == 1 {
		fmt.Println("infinity")
		return
	}

	// Числа Эйлера 2-го рода (максимум a <= 10, поэтому 11x11 достаточно)
	var E [11][11]int64
	E[1][0] = 1

	for n := 2; n <= a; n++ {
		for k := 0; k < n; k++ {
			left := int64(k+1) * E[n-1][k]
			right := int64(n-k) * func() int64 {
				if k > 0 {
					return E[n-1][k-1]
				}
				return 0
			}()
			E[n][k] = left + right
		}
	}

	// Вычисляем числитель: Σ E[a][k] * b^(a-k)
	var numerator int64 = 0
	for k := 0; k < a; k++ {
		numerator += E[a][k] * binpow(int64(b), a-k)
	}

	// Вычисляем знаменатель: (b-1)^(a+1)
	denominator := binpow(int64(b-1), a+1)

	// Сокращаем дробь
	g := gcd(numerator, denominator)
	numerator /= g
	denominator /= g

	// Выводим результат
	fmt.Print(numerator)
	if denominator != 1 {
		fmt.Printf("/%d", denominator)
	}
	fmt.Println()
}
