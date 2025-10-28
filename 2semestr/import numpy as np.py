import numpy as np
from scipy import stats
import matplotlib.pyplot as plt

# Данные
x = np.array([3.4722, 3.3557, 3.2467, 3.14465])
y = np.array([1.16, 1.11, 1.05, 0.97])

# Линейная регрессия
res = stats.linregress(x, y)
k, b = res.slope, res.intercept
k_err = res.stderr  # стандартная ошибка наклона

n = len(x)
x_mean = np.mean(x)
Sxx = np.sum((x - x_mean) ** 2)
residuals = y - (k * x + b)
sigma = np.sqrt(np.sum(residuals ** 2) / (n - 2))  # стандартное отклонение остатков
b_err = sigma * np.sqrt(1/n + x_mean**2 / Sxx)    # формула для стандартной ошибки b

print(f"Уравнение прямой: y = ({k:.9f} ± {k_err:.9f})x + {b:.9f}")
print(f"Коэффициент детерминации R² = {res.rvalue**2:.9f}")
print(f"b_err = {b_err:.9f}")

# График
plt.scatter(x, y, s=10, label="Данные")
plt.plot(x, k * x + b, color="red", label=f"y = {k:.9f}x + {b:.9f}")
plt.legend()
plt.grid()
plt.show()