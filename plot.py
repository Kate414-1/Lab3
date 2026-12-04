import matplotlib.pyplot as plt

# Читаем данные из файла data.dat
n = []
t_select = []
t_quick = []

with open("data.dat", "r") as f:
    for line in f:
        if line.startswith("#") or not line.strip():
            continue
        parts = line.split()
        if len(parts) == 3:
            n.append(int(parts[0]))
            t_select.append(float(parts[1]))
            t_quick.append(float(parts[2]))

# Настраиваем график
plt.figure(figsize=(10, 6))
plt.plot(n, t_select, 'o-', label='Прямой выбор O(N²)', color='blue', linewidth=2)
plt.plot(n, t_quick, 's-', label='Быстрая сортировка O(N log N)', color='red', linewidth=2)

plt.title('Сравнение сортировок: Прямой выбор vs Быстрая сортировка')
plt.xlabel('Количество чисел N')
plt.ylabel('Время, с')
plt.grid(True, linestyle='--', alpha=0.7)
plt.legend()

# Сохраняем картинку и показываем ее
plt.savefig('graph_linear.png', dpi=150)
plt.show()
plt.figure(figsize=(10, 6))
plt.loglog(n, t_select, 'o-', label='Прямой выбор', color='blue')
plt.loglog(n, t_quick, 's-', label='Быстрая сортировка', color='red')
plt.title('Сравнение сортировок (Лог-лог масштаб)')
plt.xlabel('Количество чисел N (лог)')
plt.ylabel('Время, с (лог)')
plt.grid(True, which="both", ls="--")
plt.legend()
plt.savefig('graph_loglog.png', dpi=150)
plt.show()