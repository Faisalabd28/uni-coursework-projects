import json
import admin
import receptionist
import customer
import technician
import sys
 
# ==== Main Login Function ====
def main():
    while True:
        try:
            with open('login.json') as login_file:
                for attempt in range(3):
                    print(f"\n=== Login Attempt {attempt + 1} of 3 ===")
                    username = input('Enter username: ')
                    password = input('Enter password: ')
                    user_role = validate_login(username, password)

                    if user_role:
                        print("\n[✓] Login successful!")
                        print("-" * 40)
                        redirect_user(user_role, username)
                        return
                    else:
                        print("\n[x] Invalid credentials. Please try again.")
                        print("-" * 40)

                print("\n[x] Maximum login attempts reached. System exiting...")
                sys.exit()


        except FileNotFoundError:
            # If login.json doesn't exist, create an admin account
            print('\nSign-up as an Admin\n')
            create_admin_account()

# ==== Validate Login Credentials ====
def validate_login(username, password):
    try:
        with open('login.json', 'r') as file:
            user_data = json.load(file)
            for user_id, data in user_data.items():
                if data['username'] == username and data['password'] == password:
                    return data['role']  # Return the user's role if credentials match
            return None  # Return None if no match is found
    except FileNotFoundError:
        print('\n❌ Error: login.json file not found.\n')
        return None

# ==== Redirect User Based on Role ====
def redirect_user(role, username):
    match role:
        case 1:
            admin.admin(username)  # Redirect to admin menu
        case 2:
            technician.tech_menu(username)  # Redirect to technician menu
        case 3:
            receptionist.receptionist(username)  # Redirect to receptionist menu
        case 4:
            customer.customer(username)  # Redirect to customer menu
        case _:
            print('\n❌ Undefined role. Please contact support.\n')

# ==== Create Admin Account ====
def create_admin_account():
    with open('login.json', 'w') as file:
        user_data = {}
        while True:
            username = input('Create a new username: ')
            password = input('Create a new password: ')
            
            if not username or not password:
                print('\nPlease enter a value')
                continue

            user_data[f'user_{username}'] = {
                'username': username,
                'password': password,
                'role': 1  # Role 1 is for admin
            }

            json.dump(user_data, file, indent=3)
            print('\n✔ Admin account created successfully!\n')
            break

# ==== Execute Main Function ====
if __name__ == "__main__":
    main()


