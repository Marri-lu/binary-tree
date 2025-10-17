import matplotlib.pyplot as plt
import pandas as pd

def plot_from_file(filename, title, output_name):
    df = pd.read_csv(filename, sep=r'\s+')

    plt.figure(figsize=(10, 6))
    plt.plot(df['Elements'], df['Time(us)'], marker='o', linestyle='-', color='blue')
    plt.xlabel("Количество элементов в дереве до вставки")
    plt.ylabel("Время вставки m элементов (сек)")
    plt.title(title)
    plt.grid(True)
    plt.savefig(output_name)

plot_from_file('insert_times.txt', 'Время вставки в дерево', 'plot_insert.png')
plot_from_file('remove_times.txt', 'Время удаления из дерева', 'plot_remove.png')
plot_from_file('search_times.txt', 'Время поиска в дереве', 'plot_search.png')

