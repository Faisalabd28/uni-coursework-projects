import json
import login  
from datetime import datetime
 

def tech_menu(username):
    while True:
        username = check_details(username)  # Update username if changed
        print(f'\n=== Welcome, Technician [{username}]! ===\n')

        while True:
            print('=== Technician Menu ===')
            print('1. View Service Details')
            print('2. Start Service')
            print('3. Complete a Service')
            print('4. Update Profile')
            print('5. Logout\n')

            try:
                choice = int(input('Enter your choice (1-5): '))
                print()  # Extra line for readability

                match choice:
                    case 1:
                        view_service()  # View service details
                    case 2:
                        start_service(username)  # Start a service
                    case 3:
                        complete_service(username)  # Complete a service
                    case 4:
                        username = update_profile(username)  # Update profile
                        tech_menu(username)  # Keep the updated username
                        print(f'\n=== Profile updated successfully! ===\n')
                    case 5:
                        print('=== Logging out... Goodbye! ===\n')
                        login.main()
                    case _:
                        print('=== Invalid choice. Please enter a number between 1-5. ===\n')
            except ValueError:
                print('=== Please enter a valid number. ===\n')
                continue


    
def view_service():

    #Displays detailed information about all services from the 'orders.json' file.

    print('\n=== Service Details ===\n')
    orders_data = {}  # Initialize to prevent NameError
    
    try:
        with open('orders.json', 'r') as file:
            orders_data = json.load(file)
    except FileNotFoundError:
        print('=== Error: "orders.json" file was not found. ===\n')
        return


    if not orders_data:
        print('=== No services found. The orders file is empty. ===\n')
        return

    total_services = len(orders_data)
    print(f'=== Total Services: {total_services} ===\n')

    # Iterate through each order and display its details
    for user_id, order_data in orders_data.items():
        print(f"=== User ID: {user_id} ===")
        print(f"  Username           : {order_data['username'] if 'username' in order_data else 'N/A'}")
        print(f"  Phone Number       : {order_data['phone_number'] if 'phone_number' in order_data else 'N/A'}")
        print(f"  Service            : {order_data['service'] if 'service' in order_data else 'N/A'}")
        print(f"  Urgency            : {order_data['urgency'] if 'urgency' in order_data else 'N/A'}")
        print(f"  Technician         : {order_data['Technician'] if 'Technician' in order_data else 'N/A'}")
        print(f"  Service Status     : {order_data['service_status'] if 'service_status' in order_data else 'N/A'}")
        print(f"  Completion Description: {order_data['completion_description'] if 'completion_description' in order_data else 'N/A'}")
        print(f"  Collection Date    : {order_data['collection_date'] if 'collection_date' in order_data else 'N/A'}")
        print('-' * 50)  # Separator for better readability


def start_service(username):
    print('\n=== Start Service ===\n')

    while True:
        customer = input("Enter customer username (type 'exit' to quit): ")

        # Allow the user to exit the loop
        if customer.lower() == 'exit':
            print('=== Exiting service completion. ===\n')
            return

        try:
            with open('orders.json', 'r') as file:
                orders_data = json.load(file)
        except FileNotFoundError:
            print('=== Error: orders.json file not found. ===\n')
            return

        user_key = f"user_{customer}"

        if user_key not in orders_data:
            print('=== User not found. Please try again. ===\n')
            continue

        data = orders_data[user_key]

        if data['Technician']:
            print(f'=== Technician [{data["Technician"]}] is already working on this service. ===\n')
            return

        if data['service_status'] != 'Not started':
            print(f'=== {customer}\'s service is already completed or ongoing. ===\n')
            return

        completion_description = input('Enter completion description: ')
        while True:
            collection_date = input('Enter collection date (YYYY-MM-DD): ')
            try:
                datetime.strptime(collection_date, '%Y-%m-%d')
                break
            except ValueError:
                print('=== Invalid date format. Please use YYYY-MM-DD. ===')

        data["completion_description"] = completion_description
        data["collection_date"] = collection_date
        data["service_status"] = "On going"
        data["Technician"] = username

        with open('orders.json', 'w') as file:
            json.dump(orders_data, file, indent=4)

        print('=== Service status changed to "On going" successfully. ===\n')
        print('=== Record successfully updated. ===\n')
        return


def complete_service(username):
    print('\n=== Complete Service ===\n')

    while True:
        customer = input("Enter customer username (type 'exit' to quit): ")

        # Allow the user to exit the loop
        if customer.lower() == 'exit':
            print('=== Exiting service completion. ===\n')
            return

        try:
            with open('orders.json', 'r') as file:
                orders_data = json.load(file)
        except FileNotFoundError:
            print('=== Error: orders.json file not found. ===\n')
            return

        user_key = f"user_{customer}"

        if user_key not in orders_data:
            print('=== User not found. Please try again. ===\n')
            continue  # Prompt the user to try again

        order = orders_data[user_key]

        # Check if the current technician is assigned to this service
        if username != order['Technician']:
            if not order['Technician']:
                print('=== No technician has started the service. ===\n')
            else:
                print(f'=== Technician [{order["Technician"]}] is already working on this service. ===\n')
            return

        # Service completion menu
        while True:
            print('\n=== Service Completion Menu ===')
            print('1. Complete the service')
            print('2. Update completion description')
            print('3. Save changes and exit\n')

            try:
                choice = int(input('Choose an option (1-3): '))
                print()  # Extra line for readability
            except ValueError:
                print('=== Please enter a valid number. ===\n')
                continue

            if choice == 1:
                if order['service_status'] != 'Completed':
                    current_date = datetime.now()
                    order["service_status"] = "Completed"
                    order["Completion_date"] = current_date.strftime('%Y-%m-%d : %H:%M:%S')
                    print('=== Service status changed to "Completed" successfully. ===\n')
                    break
                else:
                    print('=== Service is already completed. ===\n')
                

            elif choice == 2:
                completion_description = input('Enter updated completion description: ')
                order["completion_description"] = completion_description
                print('=== Completion description updated successfully. ===\n')

            elif choice == 3:
                with open('orders.json', 'w') as file:
                    json.dump(orders_data, file, indent=4)
                print('=== Saving changes... ===\n')
                return

            else:
                print('=== Invalid choice. Please choose a valid option (1-3). ===\n')

        # Save changes after completing the service
        with open('orders.json', 'w') as file:
            json.dump(orders_data, file, indent=4)
        print('=== Record successfully updated. ===\n')
        return


    
def check_details(username):
    try:
        with open('employee.json', 'r') as file:
            employee_details = json.load(file)
    except FileNotFoundError:
        print('=== Error: employee.json file not found. Adding details... ===\n')
        return add_details(username)

    for employee_id, data in employee_details.items():
        if data['username'] == username:
            if data['full_name']:
                return username
            else:
                print('=== Missing details detected. Please complete your profile. ===\n')
                return add_details(username)
    return add_details(username)


def add_details(username):
    print('\n=== Please enter missing data... ===\n')
    new_tech_details = {}

    try:
        with open('employee.json', 'r') as file:
            tech_details = json.load(file)
    except FileNotFoundError:
        tech_details = {}

    tech_found = False

    for employee_id, data in tech_details.items():
        if data['username'] == username:
            full_name = input('Enter full name: ')
            phone = input('Enter phone number: ')
            address = input('Enter address: ')
            email = input('Enter email: ')

            data['full_name'] = full_name
            data['phone_number'] = phone
            data['address'] = address
            data['email'] = email

            new_tech_details[employee_id] = data
            tech_found = True
        else:
            new_tech_details[employee_id] = data

    if tech_found:
        with open('employee.json', 'w') as file:
            json.dump(new_tech_details, file, indent=4)
        print('\n=== Data added successfully! ===\n')
        return username
    else:
        print('\n=== Error: Username not found. ===\n')
        return username


def update_profile(username):
    try:
        with open('employee.json', 'r') as file:
            user_details = json.load(file)
    except FileNotFoundError:
        print('=== Error: employee.json file not found or empty. ===\n')
        return username  # Return to the main menu

    user_key = f'user_{username}'

    if user_key not in user_details:
        print('=== User not found. ===\n')
        return username  # Ensure function exits properly

    while True:
        should_exit = False
        print('\n=== Update Profile Menu ===')
        print('1. Change Username')
        print('2. Change Password')
        print('3. Change Full Name')
        print('4. Change Phone Number')
        print('5. Change Address')
        print('6. Change Email')
        print('7. Exit\n')

        choice = input('Choose what you would like to change: ')
        print()  # Extra line for readability

        if choice == '1':
            if not should_exit:
                username = new_username(username)  # Update username properly
                username = update_profile(username)
            return username

        elif choice == '2':
            new_password(username)

        elif choice in ['3', '4', '5', '6']:
            choices(choice, user_key)

        elif choice == '7':
            print('=== Returning to the main menu... ===\n')
            should_exit = True
            return username  # Return updated username

        else:
            print('=== Invalid choice. Please try again. ===\n')
            continue



def choices(choice, user_key):
    try:
        with open('employee.json', 'r') as file:
            user_details = json.load(file)
    except FileNotFoundError:
        print('=== Error: employee.json file not found or empty. ===\n')

    if choice == '3':
        user_details[user_key]['full_name'] = input('Enter new full name: ')

    elif choice == '4':
        user_details[user_key]['phone_number'] = input('Enter new phone number: ')

    elif choice == '5':
        user_details[user_key]['address'] = input('Enter new address: ')

    elif choice == '6':
        user_details[user_key]['email'] = input('Enter new email: ')

    with open('employee.json', 'w') as file:
        json.dump(user_details, file, indent=4)
    print('\n=== Profile updated successfully! ===\n')

    return


def new_username(old_username):
    try:
        with open('login.json', 'r') as file:
            recipient_details = json.load(file)
    except FileNotFoundError:
        print('=== Error: login.json file not found ===\n')
        return old_username

    new_user = input('Enter new username: ')
    new_id = f'user_{new_user}'
    recipient_found = False
    new_recipient_details = {}

    for recipient_id, data in recipient_details.items():
        if data['username'] == new_user:
            print('=== Username already exists. Try another. ===\n')
            return old_username  # Keep old username if the new one is taken
        elif data['username'] == old_username:
            data['username'] = new_user
            new_recipient_details[new_id] = data
            recipient_found = True
        else:
            new_recipient_details[recipient_id] = data  # Preserve other receptionists

    if recipient_found:
        with open('login.json', 'w') as file:
            json.dump(new_recipient_details, file, indent=4)
        print('\n=== Username updated successfully in login.json! ===\n')
    else:
        print('\n=== Error: Username not found in login.json. ===\n')

    try:
        with open('employee.json', 'r') as file:
            employee_details = json.load(file)
    except FileNotFoundError:
        print('=== Error: employee.json file not found ===\n')
        return old_username

    employee_found = False
    new_employee_details = {}

    for employee_id, data in employee_details.items():
        if data['username'] == old_username:
            data['username'] = new_user
            new_employee_details[new_id] = data
            employee_found = True
        else:
            new_employee_details[employee_id] = data  # Preserve other employees

    if employee_found:
        with open('employee.json', 'w') as file:
            json.dump(new_employee_details, file, indent=4)
        print('\n=== Username updated successfully in employee.json! ===\n')
    else:
        print('\n=== Error: Username not found in employee.json. ===\n')

    try:
        with open('orders.json', 'r') as file:
            orders_details = json.load(file)
    except FileNotFoundError:
        print('=== Warning: orders.json file not found. ===\n')
        return new_user

    orders_found = False
    for order_id, data in orders_details.items():
        if data.get("Technician") == old_username:
            data["Technician"] = new_user
            orders_found = True

    if orders_found:
        with open('orders.json', 'w') as file:
            json.dump(orders_details, file, indent=4)
        print('\n=== Username updated successfully in orders.json! ===\n')
    else:
        print('\n=== Username not found in orders.json. ===\n')

    try:
        with open('receipt.json', 'r') as file:
            receipt_details = json.load(file)
    except FileNotFoundError:
        print('=== Warning: receipt.json file not found. ===\n')
        return new_user

    receipt_found = False
    for receipt_id, data in receipt_details.items():
        if data.get("Technician") == old_username:
            data["Technician"] = new_user
            receipt_found = True

    if receipt_found:
        with open('receipt.json', 'w') as file:
            json.dump(receipt_details, file, indent=4)
        print('\n=== Username updated successfully in receipt.json! ===\n')
    else:
        print('\n=== Username not found in receipt.json. ===\n')

    return new_user


def new_password(username):
    try:
        with open('login.json', 'r') as file:
            recipient_details = json.load(file)
    except FileNotFoundError:
        print('=== Error: login.json file not found. ===\n')
        return

    user_key = f'user_{username}'

    if user_key in recipient_details:
        new_pass = input('Enter new password: ')
        confirm_pass = input('Confirm new password: ')

        if new_pass == confirm_pass:
            recipient_details[user_key]['password'] = new_pass
            with open('login.json', 'w') as file:
                json.dump(recipient_details, file, indent=4)
            print('\n=== Password updated successfully! ===\n')
        else:
            print('=== Passwords do not match. Try again. ===\n')
    else:
        print('\n=== Error: User not found. ===\n')