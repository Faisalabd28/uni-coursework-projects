import json
import login
from datetime import datetime

# === receptionist Function ===
 

def receptionist(receptionist_username):
    receptionist_username = check_details(receptionist_username)  # updates the username

    print(f'\n=== Welcome, receptionist [{receptionist_username}]! ===\n')

    while True:
        display_menu()  # Calls menu function to display options
        try:
            choice = int(input('Choose from the menu (1-5): '))
            print()  # Extra line 

            if choice == 1:
                register_customer()  
            elif choice == 2:
                accept_payment(receptionist_username)  
            elif choice == 3:
                view_feedback()
            elif choice == 4:
                receptionist_username = update_employee_profile(receptionist_username)
                receptionist(receptionist_username)  # Keep the updated username
                print(f'\n=== Profile updated successfully! ===\n')
            elif choice == 5:
                print('=== Logging out... Goodbye! ===\n')
                login.main()
            else:
                print('=== Invalid choice. Please choose a valid option (1-5). ===\n')
        except ValueError:
            print('=== Invalid input. Please enter a number (1-5). ===\n')

# === Customer Registration ===

def register_customer():
    services = {}

    # Load customer details
    try:
        with open('customer_details.json', 'r') as file:
            customer_details = json.load(file)
    except FileNotFoundError:
        customer_details = {}

    # Load order details
    try:
        with open('orders.json', 'r') as file:
            order_details = json.load(file)
    except FileNotFoundError:
        order_details = {}

    # Check username availability
    while True:
        username = input("Enter the customer's username: ")

        try:
            with open('login.json', 'r') as f:
                login_details = json.load(f)
        except FileNotFoundError:
            login_details = {}

        found = False  # Assume the username is not found initially

        for user_id, user_data in login_details.items():
            if user_data['username'] == username:
                found = True
                break

        if found:
            print('=== Username already exists. Please try another one. ===\n')
        else:
            break

    # Collect customer details
    password = input('Enter the customer\'s password: ')
    full_name = input('Enter the customer\'s full name: ')
    email = input('Enter the customer\'s email: ')
    phone_number = input('Enter the customer\'s phone number: ')
    address = input('Enter the customer\'s address: ')

    # Read services from file
    print('\n=== Available Services ===')
    try:
        with open('service.txt', 'r') as f:
            for line in f:
                service_id, service_type, fee_normal, fee_urgent = line.strip().split(',')
                services[int(service_id)] = {
                    "service_type": service_type,
                    "normal_fee": float(fee_normal),
                    "urgent_fee": float(fee_urgent)
                }
                print(f'No: {service_id} | Service: {service_type} | Normal Fee: {fee_normal} | Urgent Fee: {fee_urgent}')
    except FileNotFoundError:
        print('=== Error: "service.txt" not found! ===\n')
        return

    # Validate service selection
    while True:
        try:
            service_choice = int(input('\nEnter the service number: '))
            if service_choice in services:
                selected_service = services[service_choice]
                break
            else:
                print('=== Invalid service number! Please select a valid service. ===\n')
        except ValueError:
            print('=== Please enter a valid number. ===\n')

    # Select urgency
    while True:
        print('\n=== Select Urgency ===')
        print('1. Normal')
        print('2. Urgent\n')
        try:
            urgency_choice = int(input('Select urgency (1 or 2): '))
            if urgency_choice == 1:
                urgency = "Normal"
                fee = selected_service["normal_fee"]
                break
            elif urgency_choice == 2:
                urgency = "Urgent"
                fee = selected_service["urgent_fee"]
                break
            else:
                print('=== Invalid choice! Please enter 1 or 2. ===\n')
        except ValueError:
            print('=== Please enter a valid number. ===\n')

    # Add to customer details
    customer_details[f'user_{username}'] = {
        "username": username,
        "full_name": full_name,
        "phone_number": phone_number,
        "address": address,
        "email": email
    }

    # Add to order details
    order_details[f'user_{username}'] = {
        "username": username,
        "phone_number": phone_number,
        "service": selected_service["service_type"],
        "urgency": urgency,
        "service_status": "Not started",
        "Technician": None,
        "payment_status": "Unpaid",
        "Completion_date": None,
        "completion_description": None,
        "collection_date": None,
        "fee": fee
    }

    # Add to login details
    login_details[f'user_{username}'] = {
        'username': username,
        'password': password,
        'role': 4  # Assuming role 4 is for customers
    }

    # Write updated data to JSON files
    with open('customer_details.json', 'w') as f:
        json.dump(customer_details, f, indent=4)

    with open('orders.json', 'w') as f:
        json.dump(order_details, f, indent=4)

    with open('login.json', 'w') as f:
        json.dump(login_details, f, indent=4)

    print('\n=== Registration successful! User details saved. ===\n')
    return

# === Payment Acceptance ===

def accept_payment(receptionist_username):
    try:
        with open('orders.json', 'r') as f:
            order_details = json.load(f)
    except FileNotFoundError:
        print('=== Error: orders.json file not found. ===\n')
        return

    try:
        with open('receipt.json', 'r') as f:
            receipt = json.load(f)
    except FileNotFoundError:
        receipt = {}

    print('\n=== Accept Payment ===')

    while True:
        customer_username = input('Enter the customer\'s username: ')
        found = False

        for order_id, data in order_details.items():
            if data['username'] == customer_username:
                technician = data['Technician']
                found = True
                break

        if not found:
            print('\n=== User not found. Please try again. ===\n')
            return

        if data['service_status'] != 'Completed':
            print(f"\n=== The service is still {data['service_status']}. Payment cannot be accepted yet. ===\n")
            return

        data['payment_status'] = 'Paid'
        current_date = datetime.now()

        print(f'\n=== Payment accepted successfully from {customer_username}! ===\n')

        # Add receipt details
        receipt[f'user_{customer_username}'] = {
            'username': customer_username,
            'service': f"{data['service']}, {data['urgency']}",
            'total_payed': data['fee'],
            'date_of_payment': current_date.strftime("%Y-%m-%d : %H:%M:%S"),
            'Customer_feedback': None,
            'Technician': technician,
            'Accepted by receptionist': receptionist_username
        }

        # Update orders.json
        with open('orders.json', 'w') as f:
            json.dump(order_details, f, indent=4)

        # Update receipt.json
        with open('receipt.json', 'w') as f:
            json.dump(receipt, f, indent=4)

        return

# === Feedback Viewing ===

def view_feedback():
    try:
        with open('receipt.json') as f:
            receipt = json.load(f)
    except FileNotFoundError:
        print('=== File not found ===')
        return

    while True:
        customer_username = input("Enter the customer's username to view their feedback: ")
        found = False

        for receipt_id, data in receipt.items():
            if customer_username == data['username']:
                found = True
                break

        if not found:
            print('=== User not found ===')
            return

        if data['Customer_feedback']:
            print('=== Customer Feedback ===')
            print(data['Customer_feedback'])
        else:
            print('=== Customer did not provide feedback ===')
        return

# === Menu Display ===

def display_menu():
    print('\n=== receptionist Menu ===')
    print('1. Register new customers and assign the requested service.')
    print('2. Accept payment from customer and generate receipt.')
    print('3. View feedback sent by customers.')
    print('4. Update own profile.')
    print('5. Logout.\n')




# faisal parts for the first login for the person

#checks if the user has logged in before and has stored data in 'employees' file

def check_details(username):
    try:
        with open('employee.json', 'r') as f:
            employee_details = json.load(f)
    except FileNotFoundError:
        print('=== Error: employee.json file not found. Adding details... ===\n')
        return add_details(username)

    for ID, data in employee_details.items():
        if data['username'] == username:
            if data['full_name']:
                return username
            else:
                print('=== Missing details detected. Please complete your profile. ===\n')
                return add_details(username)
    return add_details(username)

def add_details(username):
    print('\n=== Please enter missing data ===\n')
    new_tech_details = {}

    try:
        with open('employee.json', 'r') as f:
            tech_details = json.load(f)
    except FileNotFoundError:
        tech_details = {}

    tech_found = False

    for ID, data in tech_details.items():
        if data['username'] == username:

            full_name = input('Enter full name: ')
            phone = input('Enter phone number: ')
            address = input('Enter address: ')
            email = input('Enter email: ')

            data['full_name'] = full_name
            data['phone_number'] = phone
            data['address'] = address
            data['email'] = email

            new_tech_details[ID] = data
            tech_found = True
        else:
            new_tech_details[ID] = data

    if tech_found:
        with open('employee.json', 'w') as f:
            json.dump(new_tech_details, f, indent=4)
        print('\n=== Data added successfully! ===\n')
        return username
    else:
        print('\n=== Error: Username not found. ===\n')
        return username

def update_employee_profile(username):
    try:
        with open('employee.json', 'r') as f:
            userdetails = json.load(f)
    except FileNotFoundError:
        print('=== Error: employee.json file not found or empty. ===\n')
        return username

    user_key = f'user_{username}'

    if user_key not in userdetails:
        print('=== User not found. ===\n')
        return username

    while True:
        exit_flag = False
        print('\n=== Update Profile Menu ===')
        print('1. Change Username')
        print('2. Change Password')
        print('3. Change Full Name')
        print('4. Change Phone Number')
        print('5. Change Address')
        print('6. Change Email')
        print('7. Exit\n')

        choice = input('Choose option: ')
        print()

        if choice == '1':
            if not exit_flag:
                username = update_username(username)
                username = update_employee_profile(username)
            return username

        elif choice == '2':
            update_password(username)
        
        elif choice in ['3', '4', '5', '6']:
            update_profile_field(choice, user_key)

        elif choice == '7':
            print('Returning to main menu...\n')
            exit_flag = True
            return username

        else:
            print('=== Invalid choice. Please try again. ===\n')
            continue

    return username

def update_profile_field(choice, user_key):
    try:
        with open('employee.json', 'r') as f:
            userdetails = json.load(f)
    except FileNotFoundError:
        print('=== Error: employee.json file not found or empty. ===\n')

    if choice == '3':
        userdetails[user_key]['full_name'] = input('Enter new full name: ')
    elif choice == '4':
        userdetails[user_key]['phone_number'] = input('Enter new phone number: ')
    elif choice == '5':
        userdetails[user_key]['address'] = input('Enter new address: ')
    elif choice == '6':
        userdetails[user_key]['email'] = input('Enter new email: ')

    with open('employee.json', 'w') as f:
        json.dump(userdetails, f, indent=4)
    print('\n=== Profile updated successfully! ===\n')
    return

def update_username(old_username):
    try:
        with open('login.json', 'r') as f:
            recip_details = json.load(f)
    except FileNotFoundError:
        print('=== Error: login.json file not found ===\n')
        return old_username

    new_user = input('Enter new username: ')
    new_ID = f'user_{new_user}'

    recip_found = False
    new_recip_details = {}

    for ID, data in recip_details.items():
        if data['username'] == new_user:
            print('=== Username already exists. Try another one. ===\n')
            return old_username
        elif data['username'] == old_username:
            data['username'] = new_user
            new_recip_details[new_ID] = data
            recip_found = True
        else:
            new_recip_details[ID] = data

    if recip_found:
        with open('login.json', 'w') as f:
            json.dump(new_recip_details, f, indent=4)
        print('\n=== Username updated successfully ===\n')
    else:
        print('\n=== Error: Username not found in login.json. ===\n')

    try:
        with open('employee.json', 'r') as f:
            employee_details = json.load(f)
    except FileNotFoundError:
        print('=== Error: employee.json file not found ===\n')
        return old_username

    employee_found = False
    new_employee_details_1 = {}

    for ID, data in employee_details.items():
        if data['username'] == old_username:
            data['username'] = new_user
            new_employee_details_1[new_ID] = data
            employee_found = True
        else:
            new_employee_details_1[ID] = data

    if employee_found:
        with open('employee.json', 'w') as f:
            json.dump(new_employee_details_1, f, indent=4)
    else:
        print('\n=== Error: Username not found in employee.json. ===\n')

    try:
        with open('receipt.json', 'r') as f:
            receipt_details = json.load(f)
    except FileNotFoundError:
        print('=== Warning: receipt.json file not found. ===\n')
        return new_user

    receipt_found = False
    for ID, data in receipt_details.items():
        if data.get("Accepted by receptionist") == old_username:
            data["Accepted by receptionist"] = new_user
            receipt_found = True

    if receipt_found:
        with open('receipt.json', 'w') as f:
            json.dump(receipt_details, f, indent=4)
    else:
        print('\n=== Username not found in receipt.json. ===\n')

    return new_user

def update_password(username):
    try:
        with open('login.json', 'r') as f:
            recip_details = json.load(f)
    except FileNotFoundError:
        print('=== Error: login.json file not found. ===\n')
        return

    user_key = f'user_{username}'

    if user_key in recip_details:
        new_pass = input('Enter new password: ')
        confirm_pass = input('Confirm new password: ')

        if new_pass == confirm_pass:
            recip_details[user_key]['password'] = new_pass
            with open('login.json', 'w') as f:
                json.dump(recip_details, f, indent=4)
            print('\n=== Password updated successfully! ===\n')
        else:
            print('=== Passwords do not match. Try again. ===\n')
    else:
        print('\n=== Error: User not found. ===\n')