defmodule CountEqual do
  def run do
    # Читаем N
    n = IO.read(:line) |> String.trim() |> String.to_integer()
    
    # Читаем строку с числами
    numbers = IO.read(:line) 
              |> String.trim() 
              |> String.split() 
              |> Enum.map(&String.to_integer/1)
    
    # Считаем количество совпадений с предыдущим
    count = Enum.zip(numbers, tl(numbers))
            |> Enum.count(fn {a, b} -> a == b end)
    
    IO.puts(count)
  end
end

CountEqual.run()
