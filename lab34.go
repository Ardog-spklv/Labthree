package main

import (
	"fmt"
	"math"
)

func main() {
	var n, m int
	fmt.Scan(&n, &m)

	a := make([]int64, n)
	for i := 0; i < n; i++ {
		fmt.Scan(&a[i])
	}

	// Префиксные суммы для быстрого подсчёта суммы отрезка
	prefix := make([]int64, n+1)
	for i := 0; i < n; i++ {
		prefix[i+1] = prefix[i] + a[i]
	}

	pos := 0           // текущая позиция в массиве
	lastOpponentTake := 0 // сколько взял противник в предыдущем ходу
	var scorePavel, scoreVika int64 = 0, 0
	pavelTurn := true

	for pos < n {
		maxK := m
		if n-pos < maxK {
			maxK = n - pos
		}
		bestSum := int64(math.MinInt64)
		bestK := 1

		// Перебираем возможные k от 1 до maxK
		for k := 1; k <= maxK; k++ {
			// Вариант 2: нельзя брать столько же, сколько взял противник в прошлом ходу
			if k == lastOpponentTake {
				continue
			}

			sum := prefix[pos+k] - prefix[pos]

			if sum > bestSum {
				bestSum = sum
				bestK = k
			} else if sum == bestSum && k < bestK {
				bestK = k
			}
		}

		// Применяем ход
		if pavelTurn {
			scorePavel += bestSum
		} else {
			scoreVika += bestSum
		}
		lastOpponentTake = bestK

		pos += bestK
		pavelTurn = !pavelTurn
	}

	// Определяем победителя
	if scorePavel > scoreVika {
		fmt.Println(1)
	} else {
		fmt.Println(0)
	}
}
