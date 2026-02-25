import ctypes
import tkinter as tk
from tkinter import ttk, messagebox

class ArrayApp:
    def __init__(self, root):
        self.root = root
        self.root.title("Операции с массивами")
        self.root.geometry("600x500")
        
        self.lib = ctypes.CDLL("./lib/libarr.so")

        self.lib.create_prime_arr.argtypes = [ctypes.POINTER(ctypes.c_int), ctypes.c_size_t]
        self.lib.create_prime_arr.restype = ctypes.c_int

        self.lib.add_arr_num_after_evens.argtypes = [ctypes.POINTER(ctypes.c_int), ctypes.c_size_t, ctypes.c_int, ctypes.POINTER(ctypes.c_int)]
        self.lib.add_arr_num_after_evens.restype = ctypes.c_int

        self.lib.calc_req_arr_size_after_evens.argtypes = [ctypes.POINTER(ctypes.c_int), ctypes.c_size_t]
        self.lib.calc_req_arr_size_after_evens.restype = ctypes.c_size_t
        
        self.notebook = ttk.Notebook(root)
        
        self.prime_frame = ttk.Frame(self.notebook)
        self.notebook.add(self.prime_frame, text="Простые числа")
        self.setup_prime_frame()
        
        self.evens_frame = ttk.Frame(self.notebook)
        self.notebook.add(self.evens_frame, text="Четные числа")
        self.setup_evens_frame()
        
        self.notebook.pack(expand=True, fill="both")
    
    def setup_prime_frame(self):
        container = ttk.Frame(self.prime_frame)
        container.pack(padx=20, pady=20, fill="both", expand=True)
        
        ttk.Label(container, text="Количество простых чисел:").pack(anchor="w", pady=(0, 5))
        self.prime_count_entry = ttk.Entry(container)
        self.prime_count_entry.pack(fill="x", pady=(0, 15))
        self.prime_count_entry.insert(0, "10")
        
        ttk.Button(container, text="Сгенерировать", command=self.generate_primes).pack(pady=(0, 15))
        
        self.prime_result = tk.Text(container, height=10, width=50)
        self.prime_result.pack(fill="both", expand=True)
    
    def setup_evens_frame(self):
        container = ttk.Frame(self.evens_frame)
        container.pack(padx=20, pady=20, fill="both", expand=True)
        
        ttk.Label(container, text="Исходный массив (через запятую):").pack(anchor="w", pady=(0, 5))
        self.src_array_entry = ttk.Entry(container)
        self.src_array_entry.pack(fill="x", pady=(0, 10))
        self.src_array_entry.insert(0, "1,2,3,4,5,6")
        
        ttk.Label(container, text="Число для вставки:").pack(anchor="w", pady=(0, 5))
        self.add_num_entry = ttk.Entry(container, width=10)
        self.add_num_entry.pack(anchor="w", pady=(0, 15))
        self.add_num_entry.insert(0, "0")
        
        ttk.Button(container, text="Обработать", 
                  command=self.process_array).pack(pady=(0, 15))
        
        self.evens_result = tk.Text(container, height=10, width=50)
        self.evens_result.pack(fill="both", expand=True)
    
    def generate_primes(self):
        try:
            count = int(self.prime_count_entry.get())
            if count <= 0:
                raise ValueError
            
            arr = (ctypes.c_int * count)()
            
            result = self.lib.create_prime_arr(arr, count)
            
            if result == 0:
                primes = list(arr)[:count]
                self.prime_result.delete(1.0, tk.END)
                for prime in primes:
                    self.prime_result.insert(tk.END, f"{prime} ")
            else:
                messagebox.showerror("Ошибка", f"Код ошибки: {result}")
                
        except ValueError:
            messagebox.showerror("Ошибка", "Введите положительное целое число")
    
    def process_array(self):
        try:
            src_str = self.src_array_entry.get()
            src_array = [int(x.strip()) for x in src_str.split(",")]
            num = int(self.add_num_entry.get())
            
            src = (ctypes.c_int * len(src_array))(*src_array)
            
            required_size = self.lib.calc_req_arr_size_after_evens(src, len(src_array))
            
            dst = (ctypes.c_int * required_size)()
            
            result = self.lib.add_arr_num_after_evens(src, len(src_array), num, dst)
            
            if result == 0:
                result_array = list(dst)[:required_size]
                self.evens_result.delete(1.0, tk.END)
                for num in result_array:
                    self.evens_result.insert(tk.END, f"{num} ")
            else:
                messagebox.showerror("Ошибка", f"Код ошибки: {num}")
                
        except ValueError:
            messagebox.showerror("Ошибка", "Введите корректные целые числа")

if __name__ == "__main__":
    root = tk.Tk()
    app = ArrayApp(root)
    root.mainloop()
