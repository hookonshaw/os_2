import matplotlib.pyplot as plt
import numpy as np

# Исправленные данные (предположительно в миллисекундах)
threads = [1, 2, 4, 8, 16, 32, 64]
times = [104, 105, 108, 135, 193, 208, 225]  # в миллисекундах
T1 = times[0]

# Расчет метрик
speedup = [T1 / t for t in times]
efficiency = [s / n for s, n in zip(speedup, threads)]

print("Исправленные данные:")
print(f"{'Потоки':>8} {'Время(мс)':>10} {'Ускорение':>10} {'Эффективность':>12}")
print("-" * 50)
for i, (t, time_val, s, e) in enumerate(zip(threads, times, speedup, efficiency)):
    print(f"{t:>8} {time_val:>10} {s:>10.2f} {e:>12.2f}")

# График 1: Ускорение
plt.figure(figsize=(10, 6))
plt.plot(threads, speedup, marker='o', linewidth=2, markersize=8, label='Ускорение (S = T1 / Tn)')
plt.xlabel('Количество потоков', fontsize=12)
plt.ylabel('Ускорение', fontsize=12)
plt.title('Зависимость ускорения от количества потоков', fontsize=14)
plt.grid(True, alpha=0.3)
plt.legend()
plt.xticks(threads)
plt.savefig('speedup_graph_corrected.png', dpi=300, bbox_inches='tight')
plt.show()

# График 2: Эффективность
plt.figure(figsize=(10, 6))
plt.plot(threads, efficiency, marker='o', color='red', linewidth=2, markersize=8, label='Эффективность (E = S / n)')
plt.xlabel('Количество потоков', fontsize=12)
plt.ylabel('Эффективность', fontsize=12)
plt.title('Зависимость эффективности от количества потоков', fontsize=14)
plt.grid(True, alpha=0.3)
plt.legend()
plt.xticks(threads)
plt.axhline(y=1, color='gray', linestyle='--', alpha=0.5, label='Идеальная эффективность')
plt.savefig('efficiency_graph_corrected.png', dpi=300, bbox_inches='tight')
plt.show()