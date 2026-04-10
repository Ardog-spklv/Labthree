package main

import (
	"fmt"
)

// Проверяет, содержит ли подстрока все символы T
func containsAll(substr, T string) bool {
	countT := [256]int{}
	countSub := [256]int{}
	
	for _, c := range T {
		countT[c]++
	}
	for _, c := range substr {
		countSub[c]++
	}
	
	for _, c := range T {
		if countSub[c] < countT[c] {
			return false
		}
	}
	return true
}

func minWindow(S, T string) string {
	result := ""
	minLen := len(S) + 1
	
	// Перебираем все возможные подстроки
	for i := 0; i < len(S); i++ {
		for j := i; j < len(S); j++ {
			sub := S[i : j+1]
			if containsAll(sub, T) && len(sub) < minLen {
				minLen = len(sub)
				result = sub
			}
		}
	}
	
	if result == " " {
		return "Не найдено"
	}
	return result
}

func main() {
	fmt.Println(minWindow("ADOBECODEBANC", "ABC"))  // BANC
	fmt.Println(minWindow("a", "aa"))                // Не найдено
	fmt.Println(minWindow("aaaaaaaabb", "ab"))       // ab
}
