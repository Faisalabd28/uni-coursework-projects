import json
import login 
from datetime import datetime
 

def admin(username):
    print(f'Welcome, {username}! \n')
    try:
        with open('service.txt', 'r') as f:
            print('')
    except FileNotFoundError:
        initialize_services() # Create default services if missing
    while True:
        # Main menu options
        print('\nAdmin Menu:')
        print('1. Register staff')
        print('2. Delete staff')
        print('3. View staff')
        print('4. Update staff details')
        print('5. View reports')
        print('6. Update password')
        print('7. Manage services')
        print('8. Logout\n')

        try:
            choice = int(input('Choose option (1-8): '))
            print()

            match choice:
                case 1:
                    add_staff()  # Staff registration
                case 2:
                    delete_staff()  # Remove staff
                case 3:
                    view_staff()  # List staff
                case 4:
                    staff_new_data()
                case 5:
                    generate_report()  # Sales reports
                case 6:
                    update_password()  # Change admin password
                case 7:
                    manage_services()  # Service management
                case 8:
                    print('Logging out...')
                    login.main()  # Return to login
                case _:
                    print('Invalid choice.\n')
        except ValueError:
            print('Invalid input.\n')






def add_staff():
    """Staff registration flow"""
    while True:
        print('\n Add Receptionist or Technician Menu:')
        print('1. Add a new user')
        print('2. ↩️ Go back to the main menu\n')

        choice = int(input('Choose an option (1 or 2): '))
        print()  # Extra line for readability

        match choice:
            case 1:
                # Load existing users
                try:
                    with open('login.json', 'r') as f:
                        userdetails = json.load(f)
                except FileNotFoundError:
                    userdetails = {}

                # Role selection (1→2=Tech, 2→3=Receptionist)
                while True:
                    try:
                        role = int(input('Choose the role:\n1. Technician \n2. Receptionist \n Enter your choice (1 or 2): '))
                        if role in [1, 2]:
                            role += 1  # Adjust role value as per your logic
                            break
                        else:
                            print('Invalid input.❌\n')
                    except ValueError:
                        print('Invalid input. Please enter a number (1 or 2).❌ \n')

                # Unique username check
                while True:
                    username = input('\nAdd username: ')
                    try:
                        with open('login.json', 'r') as f:
                            login_details = json.load(f)
                    except FileNotFoundError:
                        login_details = {}

                    if f'user_{username}' in login_details:
                        print('Username already exists. Please try another one. ❌\n')
                    else:
                        break

                # Password input
                password = input('Add password: ')

                # Store user details
                userdetails[f'user_{username}'] = {'username': username, 'password': password, 'role': role}

                # Save updated details to JSON file
                with open('login.json', 'w') as f:
                    json.dump(userdetails, f, indent=2)

                print(f'\nUser {username} registered successfully! ✅\n')

                # Call admin_employee_data function 
                admin_employee_data(username)

            case 2:
                print('↩️ Returning to the main menu...\n')
                return
            case _:
                print('Invalid choice. Please enter 1 or 2. ❌\n')



def admin_employee_data(username):
    """Store additional staff details"""
    try:
        with open('employee.json', 'r') as f:
            userdetails = json.load(f)
    except FileNotFoundError:
        userdetails = {}

    print('\nAdding Employee Details:')

    # Collect employee details
    full_name = None
    phone = None
    address = None
    email = None
    experience = input('Enter years of experience: ')
    job_title = input('Enter job title: ')

    # Store employee details
    userdetails[f'user_{username}'] = {
        'username': username,
        'full_name': full_name,
        'phone_number': phone,
        'address': address,
        'email': email,
        'experience': experience,
        'job_title': job_title
    }

    # Save updated details to JSON file
    with open('employee.json', 'w') as f:
        json.dump(userdetails, f, indent=4)

    print('\nUser details added successfully! ✅\n')
    return



def staff_new_data():
    '''Function to update staff data'''
    username = input('\nEnter the employee username: ')  # Get username input

    # Try to open and read the JSON file
    try:
        with open("employee.json", "r") as f:
            staff_details = json.load(f)  # Load existing staff data
    except FileNotFoundError:
        print('Error: JSON file not found. ❌\n')  # Handle missing file
        return  # Exit function

    while True:
        new_staff_details = {}  # Dictionary to store updated data
        staff_found = False  # Flag to check if user exists

        # Loop through each employee record
        for ID, data in staff_details.items():
            if data['username'] == username:  # If username matches
                staff_found = True  # Mark user as found
                
                print('\nUpdating Employee Details: ')
                
                while True:  # Loop until a valid option is chosen
                    print('\nUpdate Menu:')
                    print('1. Change Experience ')
                    print('2. Change Job Title ')
                    print('3. Exit ↩️\n')

                    choice = input('Choose an option (1-3): ')  # Get user choice

                    if choice == '3':  # Exit option
                        print('↩️ Returning to the previous menu...\n')
                        admin(username)  # Exit while loop

                    # Match user input to update specific fields
                    match choice:
                        case '1':  # Update experience
                            experience = input('Enter the new experience value: ')
                            data['experience'] = experience
                            print('\nExperience updated successfully! ✅\n')
                        case '2':  # Update job title
                            job_title = input('Enter the new job title: ')
                            data['job_title'] = job_title
                            print('\nJob title updated successfully! ✅\n')
                        case _:  # Handle invalid input
                            print('Invalid choice. Please try again. ❌\n')
                            continue  # Restart the menu loop
                    break  # Exit menu loop after a valid update

            new_staff_details[ID] = data  # Preserve all staff data (modified or not)

        # If user was found, save the updated staff data
        if staff_found:
            with open("employee.json", "w") as f:
                json.dump(new_staff_details, f, indent=4)  # Write updated data to file
            print('Employee details updated successfully! ✅\n')
        else:
            print('Error: Username not found. ❌\n')  # Handle case where username is not found







# admin deleting reciptionist and technician (2)

def delete_staff():
    print('\nDelete User Menu:\n')
    username_to_delete = input('Enter the username to delete: ')

    # Delete from login.json
    try:
        with open('login.json', 'r') as file:
            userdata = json.load(file)
    except (FileNotFoundError):
        print('Error: login.json file not found ❌\n')
        return

    found = False
    user_key = None

    for key, data in userdata.items():
        if data.get('username') == username_to_delete:
            user_key = key
            found = True
            break

    if found:
        del userdata[user_key] #delete staff login

        with open('login.json', 'w') as file:
            json.dump(userdata, file, indent=4)

        print(f'\nUser "{username_to_delete}" deleted successfully from login records. ✅\n')
    else:
        print(f'\nUser "{username_to_delete}" not found in login records. ❌\n')

    # Delete from employee.json
    try:
        with open('employee.json', 'r') as f:
            userdata_employee = json.load(f)
    except (FileNotFoundError):
        print('Error: employee.json file not found ❌\n')
        return

    found_employee = False
    user_key_employee = None

    for key_employee, data_employee in userdata_employee.items():
        if data_employee.get('username') == username_to_delete:
            user_key_employee = key_employee
            found_employee = True
            break

    if found_employee:
        del userdata_employee[user_key_employee]

        with open('employee.json', 'w') as file:
            json.dump(userdata_employee, file, indent=4)

        print(f'User "{username_to_delete}" deleted successfully from employee records. ✅\n')
    else:
        print(f'User "{username_to_delete}" not found in employee records. ❌\n')



# veiwing only reciptioniest and technician (3)
def view_staff():
    """List all staff members"""
    print('\nView Technicians and Receptionists: ')

    try:
        with open('login.json', 'r') as f:
            allusers = json.load(f)
    except (FileNotFoundError):
        print('Error: login.json file not found ❌\n')
        return
    # Filter only staff roles (2/3)
    for id, data in allusers.items():
        if data['role'] == 2 or data['role'] == 3:
            print(f'Username: {data["username"]} | Role: {data["role"]}')

    print()  
    return




def generate_report():
    """Generate sales reports"""
    feedback_count=0
    count = 0
    total = 0
    try:
        with open('receipt.json') as f:
            records = json.load(f)  # Load JSON data
    except FileNotFoundError:
        print('No service done this month')
        return  # Exit function if file is missing

    user_year = input("\nEnter the year (YYYY): ")
    user_month = input("\nEnter the month (MM): ")
    while True:
        print('\n1. Feedbacks\n2. Total income\n3. Service count\n4. Exit')
        
        choice = int(input('\nEnter your choice: '))
            # Process records
        for id, data in records.items():
            try:
                date_str = data['date_of_payment']  # Directly access the key
                service_date = datetime.strptime(date_str, "%Y-%m-%d : %H:%M:%S")

                if service_date.year == int(user_year) and service_date.month == int(user_month):
                    count += 1
                    # Show feedbacks
                    if choice == 1:   
                        feedback_count =+ 1
                        print(f'\nCustomer Username: {data["username"]}\nService Done: {data["service"]}\nFeedback: {data["Customer_feedback"]}')
                        print('-'*40)
                    # Calculate income
                    elif choice == 2:
                        total += int(data["total_payed"])

            except ValueError:
                print(f"Skipping invalid date format: {date_str}")
        # Display results
        if choice == 1:
            print('')   
        elif choice == 2:
            print(f'\nTotal amount paid for services: {total}')
        elif choice == 3:
            print(f'\nTotal services done this month: {count}')
        elif choice == 4:
            return
        else :
            print('Invaild input')

    




# update password admin
def update_password():
    
    """Admin password change"""
    print('\nUpdate Admin Password:')

    try:
        with open('login.json', 'r') as file:
            userdata = json.load(file)
    except FileNotFoundError:
        print('Error: login.json file not found. ❌\n')
        return

    admin_found = False

    for ID, data in userdata.items():
        if data['role'] == 1:  #role 1 is for admin
            new_password = input('Enter a new password for the admin: ')
            userdata[ID]['password'] = new_password
            admin_found = True
            break

    if admin_found:
        with open('login.json', 'w') as file:
            json.dump(userdata, file, indent=4)
        print('\nAdmin password updated successfully! ✅\n')
    else:
        print('\nError: No admin found in the database. ❌\n')



# We should add an option to let admin remove a service
def initialize_services():
    with open('service.txt', 'a') as f:
        f.write('1,Remove virus or malware or spyware,50,80\n')
        f.write('2,Troubleshot and fix computer running slow,60,90\n')
        f.write('3,Laptop screen replacement,380,430\n')
        f.write('4,Laptop battery replacement,180,210\n')
        f.write('5,Operating System Format and Installation,100,150\n')
        f.write('6,Data backup and recovery,80,130\n')
    print('Default services added to the file. ✅\n')

            

def view_services():
    """Display available services"""
    print('\nAvailable Services:\n')
    try:
        with open('service.txt', 'r') as services:
            record = services.readlines()
            for line in record:
                s_no, service_t, fee_normal, fee_urgent = line.strip().split(",")
                print(f'🔢 No: {s_no} | 🛠️ Service: {service_t} | 💰 Fees: Normal: {fee_normal} or Urgent: {fee_urgent}\n')
    except FileNotFoundError:
        print('Error: service.txt file not found. ❌\n')


# maipulate services
def manage_services():
    """Service management console"""
    print('\nOpening service file...\n')
    while True:
        print('1.Add a service')
        print('2.View All service')
        print('3.Delete a service')
        print('4.Exit to main menu\n')
        choice_service_menu =  input('Choose an option from the menu: ')
        match choice_service_menu:
            case '1':
                while True:
                    with open('service.txt', 'r+') as services:
                        record = services.readlines()
                        if record:  # If file is NOT empty
                            last_line = record[-1].strip()
                            s_no, _, _, _ = last_line.split(",")
                            s_no = int(s_no) + 1
                        else:  # If file is empty
                            s_no = 1  # Start numbering from 1

                    service_t = input('Enter the service: ')

                    try:
                        fee_normal = int(input('Enter service fee (Normal): '))
                        fee_urgent = int(input('Enter service fee (Urgent): '))
                    except ValueError:
                        print('\nPlease enter valid numbers for fees. ❌\n')
                        continue

                    with open('service.txt', 'a') as services:  # Append mode to avoid overwriting
                        services.write(f'{s_no},{service_t},{fee_normal},{fee_urgent}\n')

                    print('\n✅ Service added successfully! ✅\n')
                    break

            case '2':
                view_services()

            case '3':
                view_services()
                try:
                    line_to_delete = int(input('👉 Enter the service number you want to delete: '))
                except ValueError:
                    print('\nPlease enter a valid service number. ❌\n')
                    break  # Exit case if invalid input

                # Step 1: Read all lines from the file
                with open('service.txt', 'r') as file:
                    lines = file.readlines()

                # Step 2: Filter out the deleted service and renumber
                new_lines = []
                found = False
                new_s_no = 1  # Start renumbering from 1

                for line in lines:
                    s_no, service_t, fee_normal, fee_urgent = line.strip().split(",")
                    if int(s_no) != line_to_delete:
                        new_lines.append(f"{new_s_no},{service_t},{fee_normal},{fee_urgent}\n")  # Renumbering
                        new_s_no += 1
                    else:
                        found = True  # Mark that we found the service to delete

                # Step 3: Rewrite the file with the updated service list
                with open('service.txt', 'w') as file:
                    file.writelines(new_lines)

                # Step 4: Notify the user
                if found:
                    print(f'\nService {line_to_delete} deleted successfully and renumbered! ✅\n')
                else:
                    print('\nPlease enter a valid service number. ❌\n')

            case '4':
                print('↩️ Returning to the main menu...\n')
                return 

            case _:
                print('\nInvalid option. Please enter a number between 1-4. ❌\n')
