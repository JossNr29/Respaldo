import serial
ser = serial.Serial('COM6', 9600)

dato = input("Ingresa A, B o C: ")
ser.write(dato.encode())

ser.close()
