import json
import login

def customer(username):
    while True:
        print('\n Customer menu:')
        print('1. Change requested service.')
        print('2. View service description, laptop collection date and total amount to be paid.')
        print('3. Send feedback for completed service.')
        print('4. Update profile')
        print('5. Logout\n')

        try:
            choice = int(input(' Enter your choice (1-5): '))
            print()  # Extra line for readability

            match choice:
                case 1:
                    change_service(username)
                case 2:
                    view_services(username)
                case 3:
                    feedback(username)
                case 4:
                    username = update_profile(username)
                    customer(username)  # Keep the updated username
                    print(f'\n Profile updated successfully!  \n')
                case 5:
                    print(' Logging out... Goodbye! \n')
                    login.main() #back to login
                case _:
                    print(' Invalid choice. Please enter a number between 1-5. \n') #invaild choice
        except ValueError:
            print(' Please enter a valid number. \n') #loop for invaild inputs
            continue

def change_service(username):
    '''change the service'''
    try:
        with open('orders.json') as f:
            customer_details = json.load(f)
    except FileNotFoundError:
        print(' No orders are available. ')
        return username

    service_found = False

    for id, data in customer_details.items():
        if data['username'] == username:
            if data["service_status"] == "Not started":
                present = data['service']
                urgency = data['urgency']
                print(f'\n Present Service: {present}\nUrgency: {urgency}\n')
                print(' Available Services: \n')

                try:
                    with open('service.txt', 'r') as services:
                        record = services.readlines()
                except FileNotFoundError:
                    print(' Error: service.txt file not found. ')
                    return username

                for line in record:
                    s_no, service_t, fee_normal, fee_urgent = line.strip().split(",")
                    print(f' No: {s_no} |  Service: {service_t} |  Fees: Normal: {fee_normal} or Urgent: {fee_urgent}\n')

                try:
                    choice = int(input(' Choose new service (enter the service number): '))
                    service_found = False

                    for line in record:
                        s_no, service_t, fee_normal, fee_urgent = line.strip().split(",")
                        if int(s_no) == choice:
                            service_found = True
                            print('\n Service found! \n')
                            print(f' Service Number: {s_no}')
                            print(f' Service Type: {service_t}')
                            print(f' Normal Fee: {fee_normal}')
                            print(f' Urgent Fee: {fee_urgent}\n')

                            # Fix: Add input validation for urgency choice
                            while True:
                                try:
                                    urgency_choice = int(input(' Enter the urgency:\n1. Normal\n2. Urgent\nChoice: '))
                                    if urgency_choice == 1:
                                        data['service'] = service_t
                                        data['urgency'] = 'normal'
                                        data['fee'] = fee_normal
                                        break
                                    elif urgency_choice == 2:
                                        data['service'] = service_t
                                        data['urgency'] = 'urgent'
                                        data['fee'] = fee_urgent
                                        break
                                    else:
                                        print(' Invalid choice. Please enter 1 or 2.')
                                except ValueError:
                                    print(' Invalid input. Please enter a number.')
                            break

                    if not service_found:
                        print(' Invalid service number. Please try again.')
                except ValueError:
                    print(' Please enter a valid number. \n')

            else: 
                print('Order already', data["service_status"])
                return username

    if service_found:  
        try:
            with open('orders.json', 'w') as f:
                json.dump(customer_details, f, indent=4)
            print(' Service updated successfully! \n')
        except:
            print('update service failed')


import json

def view_services(username):
    try:
        with open('orders.json') as f:
            customer_details = json.load(f)
    except FileNotFoundError:
        print('No orders are available.')
        return

    # Attempt to load receipt data, but assume empty dict if file is missing
    try:
        with open('receipt.json') as f:
            customer_receipt = json.load(f)
    except FileNotFoundError:
        customer_receipt = {}  # Assume no payments were made

    order_found = False

    for id, data in customer_details.items():
        if data['username'] == username:
            order_found = True
            print('Order found')

            if "service_status" in data:
                status = data["service_status"]
            else:
                status = "unknown"

            if data["collection_date"] is None:
                print('\nOrder still not started, service description and completion date unavailable')
                print('Total amount to be paid:', data["fee"] if "fee" in data else "N/A")
            else:
                print('\nService description:', data["service"])
                print('Laptop collection date:', data["collection_date"])
                print('Order status:', status)

                # Only mention payment if order is complete
                if status == "Completed":
                    if username in customer_receipt:
                        print('Already paid and collected')
                    else:
                        print('Order is complete but payment is still due!')

            break  # Stop searching once the order is found

    if not order_found:
        print('No orders found for you.')




# Send feedback for completed service.
def feedback(username):
    with open('orders.json') as f:
        order_describtion = json.load(f)

    try:
        with open('receipt.json') as f:
            feedback_customer = json.load(f)
    except FileNotFoundError:
        print('service not paid yet')
        return username

    describtion = "No description available"  # Initialize to avoid errors

    for id, data in order_describtion.items():
        if data['username'] == username:
            if data["service_status"] != "Completed":
                print('Order not finished')
                return username
            describtion = data['completion_description']
            break  # Stop looping once found

    recit_found = False

    for id, data in feedback_customer.items():
        if data['username'] == username:
            print('order found')
            print('\nservice description:', data['service'])
            print(describtion)
            feedback = input('\nenter feedback: ')
            data['Customer_feedback'] = feedback
            recit_found = True
            break  # Stop looping once feedback is added

    if recit_found:
        with open('receipt.json', 'w') as f:  # Fixed file write location
            json.dump(feedback_customer, f, indent=4)
        print('Service updated successfully! \n')
    else:
        print('order still not paid')  # Moved outside loop to execute only when no receipt is found

    return username

# update profile for customer
def update_profile(username):
    try:
        with open('customer_details.json', 'r') as f:
            userdetails = json.load(f)
    except FileNotFoundError:
        print(' Error: employee.json file not found or empty. \n')
        return username  # Return to the main menu

    user_key = f'user_{username}'

    if user_key not in userdetails:
        print(' User not found. \n')
        return username  # Ensure function exits properly

    while True:
        exit = False
        print('\n Update Profile Menu: ')
        print('1.  Change Username')
        print('2.  Change Password')
        print('3.  Change Full Name')
        print('4.  Change Phone Number')
        print('5.  Change Address')
        print('6.  Change Email')
        print('7.  Exit\n')

        choice = input(' Choose what you would like to change: ')
        print()  # Extra line for readability

        if choice == '1':
            if not exit:
                username = new_username(username)  # Update username properly
                username = update_profile(username)
            return username

        elif choice == '2':
            new_password(username)
        
        elif choice in ['3', '4', '5', '6']:
            choices(choice,user_key)

        elif choice == '7':
            print(' Returning to the main menu...\n')
            exit = True
            return username  # Return updated username

        else:
            print(' Invalid choice. Please try again. \n')
            continue

def choices(choice,user_key):
        try:
            with open('customer_details.json', 'r') as f:
                userdetails = json.load(f)
        except FileNotFoundError:
            print(' Error: customer_details.json file not found or empty. \n')

        if choice == '3':
            userdetails[user_key]['full_name'] = input(' Enter new full name: ')

        elif choice == '4':
            userdetails[user_key]['phone_number'] = input(' Enter new phone number: ')

        elif choice == '5':
            userdetails[user_key]['address'] = input(' Enter new address: ')

        elif choice == '6':
            userdetails[user_key]['email'] = input(' Enter new email: ')

        with open('customer_details.json', 'w') as f:
            json.dump(userdetails, f, indent=4)
        print('\n Profile updated successfully! \n')
        
        return

def new_username(u):
    try:
        with open('login.json', 'r') as f:
            username_details = json.load(f)
    except FileNotFoundError:
        print(' Error: login.json file not found \n')
        return u

    username_found = False
    new_username_details = {}

    for ID, data in username_details.items():
        if data['username'] == u:
            new_user = input(' Enter new username: ')
            new_ID = f'user_{new_user}'

            data['username'] = new_user
            new_username_details[new_ID] = data
            username_found = True
        else:
            new_username_details[ID] = data

    if username_found:
        with open('login.json', 'w') as f:
            json.dump(new_username_details, f, indent=4)
        print('\n Username updated successfully in login.json! \n')
    else:
        print('\n Error: Username not found in login.json. \n')
        return u
    
    try:
        with open('orders.json', 'r') as f:
            orders_details = json.load(f)
    except FileNotFoundError:
        print(' Error: login.json file not found \n')
        return u

    orders_found = False
    new_orders_details = {}

    for ID, data in orders_details.items():
        if data['username'] == u:
            new_ID = f'user_{new_user}'

            data['username'] = new_user
            new_orders_details[new_ID] = data
            orders_found = True
        else:
            new_orders_details[ID] = data

    if orders_found:
        with open('orders.json', 'w') as f:
            json.dump(new_orders_details, f, indent=4)
        print('\n Username updated successfully in orders.json! \n')
    else:
        print('\n Error: Username not found in orders.json. \n')
        return u

    try:
        with open('receipt.json', 'r') as f:
            receipt_details = json.load(f)
    except FileNotFoundError:
        print(' Error: receipt.json file not found \n')
        return u

    receipt_found = False
    new_receipt_details = {}

    for ID, data in receipt_details.items():
        if data['username'] == u:
            new_ID = f'user_{new_user}'

            data['username'] = new_user
            new_receipt_details[new_ID] = data
            receipt_found = True
        else:
            new_receipt_details[ID] = data

    if receipt_found:
        with open('receipt.json', 'w') as f:
            json.dump(new_receipt_details, f, indent=4)
        print('\n Username updated successfully in receipt.json! \n')
    else:
        print('\n Error: Username not found in receipt.json. \n')
        return u

    try:
        with open('customer_details.json', 'r') as f:
            customer_details = json.load(f)
    except FileNotFoundError:
        print(' Error: customer_details.json file not found \n')
        return u

    customer_details_found = False
    new_customer_details = {}

    for ID, data in customer_details.items():
        if data['username'] == u:
            new_ID = f'user_{new_user}'

            data['username'] = new_user
            new_customer_details[new_ID] = data
            customer_details_found = True
        else:
            new_customer_details[ID] = data

    if customer_details_found:
        with open('customer_details.json', 'w') as f:
            json.dump(new_customer_details, f, indent=4)
        print('\n Username updated successfully in customer_details.json! \n')
    else:
        print('\n Error: Username not found in customer_details.json. \n')
        return u
    
    return new_user

def new_password(u):
    try:
        with open('login.json', 'r') as f:
            customer_details = json.load(f)
    except FileNotFoundError:
        print(' Error: login.json file not found. \n')
        return

    user_key = f'user_{u}'

    if user_key in customer_details:
        new_pass = input(' Enter new password: ')
        customer_details[user_key]['password'] = new_pass

        with open('login.json', 'w') as f:
            json.dump(customer_details, f, indent=4)
        print('\n Password updated successfully! \n')
    else:
        print('\n Error: User not found. \n')