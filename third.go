package main

import "fmt"

func main() {
	var N int
	fmt.Scan(&N)

	numbers := make([]int, N)

	// Считываем все числа
	for i := 0; i < N; i++ {
		fmt.Scan(&numbers[i])
	}

	count := 0

	// Считаем, сколько чисел равны предыдущему
	for i := 1; i < N; i++ {
		if numbers[i] == numbers[i-1] {
			count++
		}
	}

	fmt.Println(count)
}
