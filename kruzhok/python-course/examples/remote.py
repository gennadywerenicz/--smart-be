"""3.2 Адна каманда і адказ з таймаўтам."""
import argparse
from common import add_port_args, open_serial, read_line
def main():
    p=argparse.ArgumentParser(); add_port_args(p); p.add_argument("command",nargs="?",default="LED_ON")
    a=p.parse_args(); ser=open_serial(a); ser.reset_input_buffer()
    ser.write((a.command+"\n").encode()); print(read_line(ser) or "няма адказу за 1 с")
if __name__=="__main__": main()
