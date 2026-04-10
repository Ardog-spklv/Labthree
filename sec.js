const fs = require('fs');

function main() {
    const input = fs.readFileSync(0, 'utf8').trim().split('\n');
    let pos = 0;
    
    const N = parseInt(input[pos++]);
    let meetings = [];
    
    for (let i = 0; i < N; i++) {
        let [start, end] = input[pos++].split(' ').map(Number);
        meetings.push({
            id: i + 1,
            start: start,
            end: end
        });
    }
    
    meetings.sort((a, b) => a.end - b.end);
    
    // Жадный алгоритм
    let selected = [];
    let lastEnd = 0;
    
    for (let i = 0; i < meetings.length; i++) {
        if (meetings[i].start >= lastEnd) {
            selected.push(meetings[i].id);
            lastEnd = meetings[i].end;
        }
    }
    
    // Сортируем номера для вывода
    selected.sort((a, b) => a - b);
    
    console.log(selected.length + ", " + selected.join(' '));
}

main();
