# Inventory Management System

A robust C++-based inventory management system designed to help businesses efficiently manage their inventory, suppliers, and transactions.

## Features

### Product Management
- Add, update, and delete products
- Track product SKU, price, quantity, and reorder levels
- Monitor perishable items with expiration dates
- Categorize products for better organization

### Supplier Management
- Maintain supplier information including contact details
- Track supplier ratings and delivery lead times
- Manage supplier-product relationships
- Monitor supplier performance

### Category Management
- Create and manage product categories
- Organize products into logical groups
- Add descriptions for better categorization

### Transaction Management
- Record purchase and sale transactions
- Track transaction history
- Generate detailed transaction reports
- Monitor customer and supplier interactions

### Stock Management
- Real-time stock level monitoring
- Low stock alerts
- Automatic reorder level tracking
- Stock movement history

### User Management
- Role-based access control (Admin/Staff)
- Secure authentication system
- User activity tracking
- User permission management

### Reporting
- Transaction history by date range
- Product-specific transaction reports
- Supplier-specific transaction reports
- Stock level reports

## Technical Details

### System Requirements
- C++11 or higher
- Standard C++ libraries
- Windows operating system

### Project Structure
- `InventorySystem.h` - Core system class and entity definitions
- `InventorySystem.cpp` - Implementation of core system functionality
- `main.cpp` - Main application entry point and user interface
- `inventory_system.exe` - Compiled executable

### Key Classes
- `Entity` - Base class for all system entities
- `Product` - Product management and tracking
- `Supplier` - Supplier information and management
- `Category` - Product categorization
- `Transaction` - Purchase and sale tracking
- `User` - User management and authentication
- `InventorySystem` - Main system class coordinating all operations

## Getting Started

1. Clone the repository
2. Compile the source files using a C++ compiler
3. Run the executable `inventory_system.exe`

## Running the Application

### Prerequisites
- Windows operating system
- C++ compiler (e.g., MinGW, Visual Studio)
- Basic knowledge of command-line operations

### Compilation Instructions
1. Open Command Prompt or PowerShell
2. Navigate to the project directory:
   ```bash
   cd path/to/inventory
   ```
3. Compile the source files:
   ```bash
   g++ -std=c++11 main.cpp InventorySystem.cpp -o inventory_system
   ```

### Running the Program
1. After successful compilation, run the executable:
   ```bash
   ./inventory_system
   ```
   or
   ```bash
   inventory_system.exe
   ```

### First-Time Setup
1. When you first run the program, you'll need to create an admin account
2. Follow the on-screen prompts to:
   - Create an admin username and password
   - Set up initial categories
   - Add your first supplier
   - Add initial products to inventory

### Common Operations
1. Log in using your credentials
2. Use the menu system to:
   - Add/update/delete products
   - Manage suppliers
   - Process transactions
   - Generate reports
3. Use the 'Help' option (if available) for detailed instructions
4. To exit the program, select the 'Exit' option from the main menu

### Troubleshooting
- If you encounter compilation errors, ensure you have the correct C++ compiler installed
- Make sure all source files are in the same directory
- Check that you have write permissions in the directory
- If the program crashes, check the console for error messages

## Usage

The system provides a command-line interface for all operations. Users can:
1. Log in with appropriate credentials
2. Navigate through the menu system
3. Perform inventory management operations
4. Generate reports and view statistics

## Security

- Password-protected user accounts
- Role-based access control
- Secure authentication system
- User activity logging

## Contributing

Feel free to submit issues and enhancement requests.

## License

This project is licensed under the MIT License - see the LICENSE file for details. 