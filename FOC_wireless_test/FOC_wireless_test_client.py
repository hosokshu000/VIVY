import requests

url = "http://192.168.4.1/data"

while True:
    data = input("Enter velocity: ") # Motor velocity in rad/s

    response = requests.post(url, data=data)

    print(response.text)
    print()