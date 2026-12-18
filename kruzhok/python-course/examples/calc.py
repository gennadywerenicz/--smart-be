"""1.2 Калькулятар току па шунце. Без платы."""
def main():
    adc=float(input("ADC 0-4095: ")); shunt=float(input("Шунт, Ом (0.001): "))
    gain=float(input("Узмацненне (10): "))
    if shunt<=0 or gain<=0: raise SystemExit("Шунт і ўзмацненне павінны быць > 0")
    volt=adc*3.3/4095.0; current=volt/shunt/gain
    print(f"Напружанне на ўваходзе АЦП: {volt:.3f} В, ток: {current:.2f} А")
    print("Праверка: ADC=2048, шунт=0.001, узмацненне=10 -> каля 165 А; для 16.5 А ўзмацненне павінна быць 100")
if __name__=="__main__": main()
