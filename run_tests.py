import os
import subprocess
import glob
import json
import sys
import difflib
import platform

def build_compiler():
    print("====================================")
    print("Building Compiler...")
    print("====================================")
    
    is_windows = platform.system() == "Windows"
    
    flex_cmd = "flex"
    bison_cmd = "bison"
    if is_windows:
        if os.path.exists(r"C:\msys64\usr\bin\flex.exe"):
            flex_cmd = r"C:\msys64\usr\bin\flex.exe"
        if os.path.exists(r"C:\msys64\usr\bin\bison.exe"):
            bison_cmd = r"C:\msys64\usr\bin\bison.exe"

    # Run flex
    try:
        subprocess.run([flex_cmd, "lexer.l"], check=True, capture_output=True)
    except Exception as e:
        print(f"Warning: Failed to run flex ({flex_cmd}): {e}. Trying to use existing compiler.")
        return os.path.exists("compiler.exe") or os.path.exists("compiler")

    # Run bison
    try:
        subprocess.run([bison_cmd, "-d", "parser.y"], check=True, capture_output=True)
    except Exception as e:
        print(f"Warning: Failed to run bison ({bison_cmd}): {e}. Trying to use existing compiler.")
        return os.path.exists("compiler.exe") or os.path.exists("compiler")

    # Run gcc
    output_bin = "compiler.exe" if is_windows else "compiler"
    try:
        subprocess.run([
            "gcc", "lex.yy.c", "parser.tab.c", "ast.c", "ir.c", "symbol.c",
            "-o", output_bin
        ], check=True, capture_output=True)
        print("Compiler built successfully.")
        return True
    except Exception as e:
        print(f"Warning: Failed to run gcc: {e}. Trying to use existing compiler.")
        return os.path.exists(output_bin)

def run_tests():
    is_windows = platform.system() == "Windows"
    compiler = "./compiler.exe" if is_windows else "./compiler"
    
    # Check if compiler exists
    if not os.path.exists(compiler):
        if is_windows and os.path.exists("compiler"):
            compiler = "./compiler"
        elif not is_windows and os.path.exists("compiler.exe"):
            compiler = "./compiler.exe"
        else:
            print(f"Error: Compiler executable '{compiler}' not found. Please build it first.")
            return False

    test_dir = "./testcases"
    test_files = glob.glob(os.path.join(test_dir, "*.txt"))
    # Sort files naturally by extracting numeric parts
    def get_num(filename):
        base = os.path.basename(filename)
        digits = ''.join(filter(str.isdigit, base))
        return int(digits) if digits else 999999
    test_files.sort(key=get_num)
    
    passed_count = 0
    failed_count = 0
    results = []
    
    print("====================================")
    print("Running Compiler Test Suite")
    print("====================================")
    
    for test_file in test_files:
        test_name = os.path.basename(test_file)
        json_file = test_file.replace(".txt", ".json")
        
        # Load configuration
        config = {
            "input": "5\n",
            "expected_compiler_exit_code": 0,
            "expected_compiler_output": "",
            "expected_program_exit_code": 0,
            "expected_program_output": None
        }
        
        if os.path.exists(json_file):
            try:
                with open(json_file, 'r', encoding='utf-8') as f:
                    user_config = json.load(f)
                    config.update(user_config)
            except Exception as e:
                print(f"[FAIL] {test_name}: Failed to parse configuration JSON: {e}")
                failed_count += 1
                results.append((test_name, False, f"JSON parse error: {e}"))
                continue

        # Run compiler with test file as stdin
        compiler_passed = True
        compiler_err_msg = ""
        actual_compiler_output = ""
        actual_compiler_exit = 0
        
        try:
            with open(test_file, 'r', encoding='utf-8') as f_in:
                process = subprocess.run(
                    [compiler],
                    stdin=f_in,
                    capture_output=True,
                    text=True,
                    timeout=5
                )
                actual_compiler_exit = process.returncode
                actual_compiler_output = process.stdout + process.stderr
        except Exception as e:
            compiler_passed = False
            compiler_err_msg = f"Failed to execute compiler: {e}"
            actual_compiler_exit = -1
            actual_compiler_output = ""
            
        if compiler_passed:
            expected_comp_exit = config["expected_compiler_exit_code"]
            expected_comp_out = config["expected_compiler_output"]
            
            if actual_compiler_exit != expected_comp_exit:
                compiler_passed = False
                compiler_err_msg = f"Compiler exited with code {actual_compiler_exit}, expected {expected_comp_exit}"
            elif expected_comp_out and expected_comp_out not in actual_compiler_output:
                compiler_passed = False
                compiler_err_msg = f"Expected compiler output '{expected_comp_out}' not found in actual output:\n{actual_compiler_output}"

        if not compiler_passed:
            print(f"[FAIL] {test_name} - Compiler Phase failed")
            print(f"  Reason: {compiler_err_msg}")
            failed_count += 1
            results.append((test_name, False, compiler_err_msg))
            continue
            
        # If compiler was expected to fail, we stop here (passed negative test)
        if config["expected_compiler_exit_code"] != 0:
            print(f"[PASS] {test_name} (Negative test, compiler failed as expected)")
            passed_count += 1
            results.append((test_name, True, ""))
            continue
            
        # Compile generated output.c
        output_c = "output.c"
        if not os.path.exists(output_c):
            err = "output.c was not generated by compiler"
            print(f"[FAIL] {test_name} - Code Generation Phase failed")
            print(f"  Reason: {err}")
            failed_count += 1
            results.append((test_name, False, err))
            continue
            
        prog_bin = "./program.exe" if is_windows else "./program"
        # Compile using gcc
        try:
            gcc_proc = subprocess.run(
                ["gcc", output_c, "-o", prog_bin],
                capture_output=True,
                text=True,
                timeout=5
            )
            gcc_exit = gcc_proc.returncode
            gcc_err = gcc_proc.stderr
        except Exception as e:
            gcc_exit = -1
            gcc_err = str(e)
            
        if gcc_exit != 0:
            err = f"gcc failed to compile output.c:\n{gcc_err}"
            print(f"[FAIL] {test_name} - Target Compilation Phase failed")
            print(f"  Reason: {err}")
            failed_count += 1
            results.append((test_name, False, err))
            # Cleanup output.c
            try: os.remove(output_c)
            except: pass
            continue
            
        # Run the transpiled program
        program_passed = True
        program_err_msg = ""
        actual_program_output = ""
        actual_program_exit = 0
        
        try:
            run_proc = subprocess.run(
                [prog_bin],
                input=config["input"],
                capture_output=True,
                text=True,
                timeout=5
            )
            actual_program_exit = run_proc.returncode
            actual_program_output = run_proc.stdout
        except Exception as e:
            program_passed = False
            program_err_msg = f"Transpiled program failed to run: {e}"
            actual_program_exit = -1
            actual_program_output = ""
            
        if program_passed:
            expected_prog_exit = config["expected_program_exit_code"]
            expected_prog_out = config["expected_program_output"]
            
            if actual_program_exit != expected_prog_exit:
                program_passed = False
                program_err_msg = f"Program exited with code {actual_program_exit}, expected {expected_prog_exit}"
                if run_proc.stderr:
                    program_err_msg += f"\nStderr:\n{run_proc.stderr}"
            elif expected_prog_out is not None:
                # Normalize newlines and strip whitespace
                actual_norm = "\n".join(line.strip() for line in actual_program_output.strip().splitlines())
                expected_norm = "\n".join(line.strip() for line in expected_prog_out.strip().splitlines())
                if actual_norm != expected_norm:
                    program_passed = False
                    # Generate diff
                    diff = list(difflib.unified_diff(
                        expected_norm.splitlines(keepends=True),
                        actual_norm.splitlines(keepends=True),
                        fromfile="expected",
                        tofile="actual"
                    ))
                    diff_str = "".join(diff)
                    program_err_msg = f"Program stdout mismatch.\nExpected:\n{expected_norm}\nActual:\n{actual_norm}\n--- Diff ---\n{diff_str}"
                    
        # Cleanup binary and output.c
        try: os.remove(output_c)
        except: pass
        try: os.remove(prog_bin)
        except: pass
        
        if program_passed:
            print(f"[PASS] {test_name}")
            passed_count += 1
            results.append((test_name, True, ""))
        else:
            print(f"[FAIL] {test_name} - Program Execution Phase failed")
            print(f"  Reason: {program_err_msg}")
            failed_count += 1
            results.append((test_name, False, program_err_msg))
            
    print("\n====================================")
    print("Test Summary")
    print("====================================")
    print(f"Total tests : {passed_count + failed_count}")
    print(f"Passed      : {passed_count}")
    print(f"Failed      : {failed_count}")
    
    if failed_count > 0:
        print("\nFailed Tests Detail:")
        for name, passed, detail in results:
            if not passed:
                print(f"\n* {name}:")
                print(detail)
        return False
        
    return True

if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser(description="Compiler Test Runner")
    parser.add_argument("--build", action="store_true", help="Build the compiler first")
    args = parser.parse_args()
    
    if args.build:
        success = build_compiler()
        if not success:
            print("Failed to build compiler, aborting tests.")
            sys.exit(1)
            
    success = run_tests()
    sys.exit(0 if success else 1)
