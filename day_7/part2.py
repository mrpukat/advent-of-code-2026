import z3

def solve(variables, at, ft, bt):
    s = z3.Solver()
    variables = list(variables)

    var = []
    index = 0
    for v in variables:
        var += [z3.Real(v)]

    #print(var)

    for c in at:
        s.add(var[variables.index(c[0])] == int(c[1]))

    for c in ft:
        s.add(var[variables.index(c[0])] == int(c[1]) + var[variables.index(c[2])])

    for c in bt:
        s.add(2*var[variables.index(c[0])] == var[variables.index(c[1])] + var[variables.index(c[2])])


    if s.check() == z3.sat:
        m = s.model()
        return m[var[variables.index("X")]]  
    else:
        raise "unsat"

with open("data.txt", "r") as f:
    variables = set()
    at_x = set()
    at_y = set()
    fr_x = set()
    fr_y = set()
    bt = set()
    for line in f:
        line = line.replace('\n', '')
        line = line.replace('+', '')
        if "at" in line:
            v = line.split(' ')[0]
            coord = line.split(' ')[-1]
            variables.add(v)
            at_x.add((v, coord.split(',')[0]))
            at_y.add((v, coord.split(',')[1]))
        elif "from" in line:
            v = line.split(' ')[0]
            v_dep = line.split(' ')[-1]
            const = line.split(' ')[2]
            variables.add(v)
            variables.add(v_dep)
            fr_x.add((v, const.split(',')[0], v_dep))
            fr_y.add((v, const.split(',')[1], v_dep))
        elif "between" in line:
            v = line.split(' ')[0]
            v_dep1 = line.split(' ')[3]
            v_dep2 = line.split(' ')[-1]
            variables.add(v)
            variables.add(v_dep1)
            variables.add(v_dep2)
            bt.add((v, v_dep1, v_dep2))
        
    print(solve(variables, at_x, fr_x, bt), ",", solve(variables, at_y, fr_y, bt))

