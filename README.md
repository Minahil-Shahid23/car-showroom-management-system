# 🚗 Car Showroom Management System  

A **C++ GUI application** built with **SFML** to streamline showroom operations.  
The system provides **role-based dashboards** for Manager, Employee, and Customer — each with tailored features — wrapped in a consistent and modern UI.  

---

## ✨ Features  

### 🔑 Role-Based Dashboards  
- 👔 **Manager**  
  - Full control over inventory and employees  
  - Access to complete sales and purchase reports  

- 🧑‍💼 **Employee**  
  - Manage cars and customer records  
  - Record sales and handle transactions  

- 🙋 **Customer**  
  - Create account & login  
  - Browse available cars and make purchases  

### 🛠️ Core Functionalities  
- 🚙 Car Inventory Management — Add, update, delete car records  
- 👥 Customer Management — Maintain customer profiles and history  
- 💰 Sales & Purchases — Securely log all transactions  
- 📊 Reports — Manager-level analytics for stock and sales  
- 🎨 Unified UI — All windows follow the same design (colors, fonts, buttons, layout)  


---

## ⚙️ Tech Stack  

- **Language:** C++  
- **Graphics Library:** [SFML](https://www.sfml-dev.org/)  
- **Concepts:** Object-Oriented Programming (OOP), Role-Based Access Control  

---

## 🚀 Getting Started  

### Prerequisites  
- Install a C++ compiler (e.g., GCC, MinGW, MSVC)  
- Install **SFML 2.5+** library  

### Run Locally  
```bash
# Clone the repository
git clone https://github.com/Minahil-Shahid23/car-showroom-management-system.git
cd car-showroom-management-system

# Compile with SFML
g++ src/*.cpp -o showroom -lsfml-graphics -lsfml-window -lsfml-system

# Run the executable
./showroom

