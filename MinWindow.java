import java.util.*;

public class MinWindow {
    
    // Проверяет, содержит ли подстрока все символы T
    public static boolean containsAll(String substr, String t) {
        int[] countT = new int[256];
        int[] countSub = new int[256];
        
        for (char c : t.toCharArray()) {
            countT[c]++;
        }
        for (char c : substr.toCharArray()) {
            countSub[c]++;
        }
        
        for (char c : t.toCharArray()) {
            if (countSub[c] < countT[c]) {
                return false;
            }
        }
        return true;
    }
    
    public static String minWindow(String s, String t) {
        String result = "";
        int minLen = s.length() + 1;
        
        // Перебираем все возможные подстроки
        for (int i = 0; i < s.length(); i++) {
            for (int j = i; j < s.length(); j++) {
                String sub = s.substring(i, j + 1);
                if (containsAll(sub, t) && sub.length() < minLen) {
                    minLen = sub.length();
                    result = sub;
                }
            }
        }
        
        return result.isEmpty() ? "Не найдено" : result;
    }
    
    public static void main(String[] args) {
        System.out.println(minWindow("ADOBECODEBANC", "ABC"));  // BANC
        System.out.println(minWindow("a", "aa"));                // Не найдено
        System.out.println(minWindow("aaaaaaaabb", "ab"));       // ab
    }
}
