package main

import (
	"fmt"
	"sort"
)

type Meeting struct {
	id    int
	start int
	end   int
}

func main() {
	var N int
	fmt.Scan(&N)

	meetings := make([]Meeting, N)

	for i := 0; i < N; i++ {
		meetings[i].id = i + 1
		fmt.Scan(&meetings[i].start, &meetings[i].end)
	}

	// Сортируем по времени окончания
	sort.Slice(meetings, func(i, j int) bool {
		return meetings[i].end < meetings[j].end
	})

	// Жадный алгоритм
	selected := []int{}
	lastEnd := 0

	for _, m := range meetings {
		if m.start >= lastEnd {
			selected = append(selected, m.id)
			lastEnd = m.end
		}
	}

	// Сортируем номера в порядке возрастания
	sort.Ints(selected)

	// Вывод
	fmt.Printf("%d, ", len(selected))
	for i, id := range selected {
		if i > 0 {
			fmt.Print(" ")
		}
		fmt.Print(id)
	}
	fmt.Println()
}
