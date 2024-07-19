while True:
    try:
        line = input()
    except EOFError:
        break
    
    if not ':' in line:
        continue
    
    address, data = line.split(':')
    if address == '{address':
        continue
    
    data = data.replace('-', '').split()
    print(' '.join(data), end = ' ')

print()