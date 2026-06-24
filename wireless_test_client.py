import requests

url = "http://192.168.4.1/data"

while True:
    data = input("Enter data: ") # RGB from 0-255, separated by spaces

    response = requests.post(url, data=data)

    print(response.text)
    print()