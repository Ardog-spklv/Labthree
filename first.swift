import Foundation

// Проверяет, содержит ли подстрока все символы T
func containsAll(_ substr: String, _ t: String) -> Bool {
    var countT = [Int](repeating: 0, count: 256)
    var countSub = [Int](repeating: 0, count: 256)
    
    for c in t.unicodeScalars {
        countT[Int(c.value)] += 1
    }
    for c in substr.unicodeScalars {
        countSub[Int(c.value)] += 1
    }
    
    for c in t.unicodeScalars {
        if countSub[Int(c.value)] < countT[Int(c.value)] {
            return false
        }
    }
    return true
}

func minWindow(_ s: String, _ t: String) -> String {
    var result = ""
    var minLen = s.count + 1
    
    let sArray = Array(s)
    
    // Перебираем все возможные подстроки
    for i in 0..<sArray.count {
        for j in i..<sArray.count {
            let sub = String(sArray[i...j])
            if containsAll(sub, t) && sub.count < minLen {
                minLen = sub.count
                result = sub
            }
        }
    }
    
    return result.isEmpty ? "Не найдено" : result
}

// Тестирование
print(minWindow("ADOBECODEBANC", "ABC"))  // BANC
print(minWindow("a", "aa"))                // Не найдено
print(minWindow("aaaaaaaabb", "ab"))       // ab
