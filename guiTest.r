import tkinter as tk

def show_input():
    user_input = entry.get()
    result_label.config(text=f"You typed: {user_input}")

root = tk.Tk()
root.title("macOS Tkinter Test")
root.geometry("300x180")

tk.Label(root, text="Enter something:").pack(pady=10)

entry = tk.Entry(root, font=("Helvetica", 12))
entry.pack()
entry.focus_set()

tk.Button(root, text="Submit", command=show_input).pack(pady=10)

result_label = tk.Label(root, text="", font=("Helvetica", 12))
result_label.pack(pady=10)

root.mainloop()
