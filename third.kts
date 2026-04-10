fun main() {
    val n = readLine()?.toIntOrNull() ?: return
    val numbers = readLine()?.split(' ')?.mapNotNull { it.toIntOrNull() } ?: return
    
    var count = 0
    for (i in 1 until n) {
        if (numbers[i] == numbers[i - 1]) {
            count++
        }
    }
    
    println(count)
}
