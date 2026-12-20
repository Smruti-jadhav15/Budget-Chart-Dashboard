CREATE DATABASE IF NOT EXISTS budget_dashboard;

USE budget_dashboard;

CREATE TABLE IF NOT EXISTS transactions (
    id INT AUTO_INCREMENT PRIMARY KEY,
    type ENUM('Salary', 'Expense', 'Dividend', 'Commission') NOT NULL,
    category VARCHAR(50) NOT NULL,
    amount DECIMAL(10,2) NOT NULL,
    description VARCHAR(200),
    transaction_date DATE NOT NULL
);