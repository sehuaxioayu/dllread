# Enhanced DLL Reader Implementation

import os
import pefile
import colorama
from colorama import Fore, Style

colorama.init(autoreset=True)

class EnhancedDLLReader:
    def __init__(self, dll_path):
        self.dll_path = dll_path
        self.pe = None

    def load_dll(self):
        try:
            self.pe = pefile.PE(self.dll_path)
            print(Fore.GREEN + f"Successfully loaded: {self.dll_path}")
        except Exception as e:
            print(Fore.RED + f"Error loading DLL: {e}")

    def analyze_imports(self):
        if not self.pe:
            print(Fore.YELLOW + "DLL not loaded.")
            return
        print(Fore.CYAN + "Analysis of Import Table:")
        try:
            for entry in self.pe.DIRECTORY_ENTRY_IMPORT:
                print(Fore.YELLOW + f"DLL: {entry.dll.decode('utf-8')}")
                for imp in entry.imports:
                    print(Fore.BLUE + f"  Function: {imp.name.decode('utf-8')} | Address: {hex(imp.address)}")
        except Exception as e:
            print(Fore.RED + f"Error analyzing imports: {e}")

    def detect_iat_hooks(self):
        if not self.pe:
            print(Fore.YELLOW + "DLL not loaded.")
            return
        print(Fore.CYAN + "IAT Hook Detection:")
        try:
            for entry in self.pe.DIRECTORY_ENTRY_IMPORT:
                for imp in entry.imports:
                    original_address = hex(imp.address)
                    current_address = self.pe.get_data(imp.address, 4)
                    if original_address != current_address:
                        print(Fore.RED + f"Potential hook detected for {imp.name.decode('utf-8')} at address {original_address}")
                    else:
                        print(Fore.GREEN + f"No hook detected for {imp.name.decode('utf-8')} at address {original_address}")
        except Exception as e:
            print(Fore.RED + f"Error detecting IAT hooks: {e}")

    def check_security_features(self):
        if not self.pe:
            print(Fore.YELLOW + "DLL not loaded.")
            return
        print(Fore.CYAN + "Security Features Detection:")
        try:
            is_dll = 'DLL' in self.pe.OPTIONAL_HEADER.Subsystem.name
            if is_dll:
                print(Fore.GREEN + "This is a valid DLL file.")
            else:
                print(Fore.RED + "This is not a valid DLL file.")

            safe_execution = not (self.pe.OPTIONAL_HEADER.DllCharacteristics & 0x40)
            if safe_execution:
                print(Fore.GREEN + "Safe execution mode is enabled.")
            else:
                print(Fore.RED + "Warning: Unsafe execution mode detected.")
        except Exception as e:
            print(Fore.RED + f"Error checking security features: {e}")

    def run_analysis(self):
        self.load_dll()
        self.analyze_imports()
        self.detect_iat_hooks()
        self.check_security_features()


if __name__ == '__main__':
    dll_path = input(Fore.MAGENTA + 'Enter the path of the DLL to analyze: ')
    dll_reader = EnhancedDLLReader(dll_path)
    dll_reader.run_analysis() 
