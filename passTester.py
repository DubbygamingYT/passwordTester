import string 
import tkinter as tk
from tkinter import messagebox

def check_strength(password): #(password) - input
    
    #variables
    length = len(password)
    score = len(password)
    has_upper = any(c.isupper() for c in password)
    has_digit = any(c.isdigit() for c in password)
    has_special = any(c in string.punctuation for c in password)
    length_valid = 7 <= length <= 14
    
    #collect missing requirement messages
    messages = []
    if not has_upper: 
        messages.append("Missing Uppercase Letter")
    if not has_special:
        messages.append("Missing Special Character")
    if not has_digit:
        messages.append("Missing Number")
    if not length_valid:
        messages.append("Length must be between 7 and 14")

    if messages:
        return "\n".join(messages), score

    #scores
    if score >= 13:
        strength = "Very Strong"
    elif score >= 10:
        strength = "Strong"
    elif score >= 7:
        strength = "Moderate"
    else:
        strength = "Weak"
    return strength, score, ""

#GUI
def on_check():
    pwd = entry.get()
    strength, score, notes = check_strength(pwd)
    result_label.config(text=f"Strength: {strength}\nScore: {score}")
    notes_label.config(text=notes)

# GUI Setup
root = tk.Tk()
root.title("Password Strength Checker")
root.geometry("400x250")
root.resizable(False, False)

tk.Label(root, text="Enter Password:", font=("Arial", 12)).pack(pady=10)
entry = tk.Entry(root, show="•", font=("Arial", 12))
entry.pack()
entry.focus_set()


tk.Button(root, text="Check Strength", command=on_check).pack(pady=10)

result_label = tk.Label(root, text="", font=("Arial", 12, "bold"))
result_label.pack()

notes_label = tk.Label(root, text="", font=("Arial", 10), fg="red", justify="left")
notes_label.pack(pady=5)

root.mainloop()


#Test




