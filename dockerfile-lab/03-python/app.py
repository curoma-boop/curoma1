import sys, platform
print("Привет из Python в Docker! Выполнил: Тимур")
print("Python:", sys.version.split()[0], "| OS:", platform.platform())
print("Сумма 1..100 =", sum(range(1, 101)))
