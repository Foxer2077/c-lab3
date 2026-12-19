# plot.py - строит график по файлу results.csv (нужен matplotlib)
import csv
import matplotlib
matplotlib.use("Agg")   # рисуем сразу в файл, без окна
import matplotlib.pyplot as plt

sizes = []
insertion = []
merge = []

with open("results.csv") as f:
    for row in csv.DictReader(f):
        sizes.append(int(row["size"]))
        insertion.append(float(row["insertion"]))
        merge.append(float(row["merge"]))

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))

# левый график: обычные оси
ax1.plot(sizes, insertion, "o-", label="Прямое включение")
ax1.plot(sizes, merge, "s-", label="Слияние")
ax1.set_title("Время сортировки (обычный масштаб)")
ax1.set_xlabel("Количество чисел n")
ax1.set_ylabel("Время, с")
ax1.grid(True)
ax1.legend()

# правый график: логарифмические оси (видно наклон кривых)
ax2.plot(sizes, insertion, "o-", label="Прямое включение")
ax2.plot(sizes, merge, "s-", label="Слияние")
ax2.set_xscale("log")
ax2.set_yscale("log")
ax2.set_title("Время сортировки (логарифмический масштаб)")
ax2.set_xlabel("Количество чисел n")
ax2.set_ylabel("Время, с")
ax2.grid(True, which="both")
ax2.legend()

plt.tight_layout()
plt.savefig("graph.png", dpi=150)
print("График сохранён в graph.png")
