class Meeting:
    def __init__(self, id, start, end):
        self.id = id
        self.start = start
        self.end = end

def main():
    N = int(input())
    
    meetings = []
    
    for i in range(N):
        start, end = map(int, input().split())
        meetings.append(Meeting(i + 1, start, end))
    
    # Сортируем по времени окончания
    meetings.sort(key=lambda m: m.end)
    
    # Жадный алгоритм
    selected = []
    last_end = 0
    
    for m in meetings:
        if m.start >= last_end:
            selected.append(m.id)
            last_end = m.end
    
    # Сортируем номера в порядке возрастания
    selected.sort()
    
    # Вывод
    print(f"{len(selected)}, ", end="")
    for i, id in enumerate(selected):
        if i > 0:
            print(" ", end="")
        print(id, end="")
    print()

if __name__ == "__main__":
    main()
