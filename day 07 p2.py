from z3 import Int, Optimize, And

ls = """"""

xs, ys = {}, {}
def pt(v):
    if v not in xs:
        xs[v]=Int(f"{v}x")
        ys[v]=Int(f"{v}y")
    return xs[v], ys[v]

s = Optimize()

for l in ls.split("\n"):
    p = l.split(" ")
    if (p[2]=="at"):
        x, y  = pt(p[0])
        nx, ny = map(int, p[3].split(","))
        s.add_soft(And(x==nx, y==ny))
    elif (p[2]=="between"):
        ax, ay = pt(p[0])
        bx, by = pt(p[3])
        cx, cy = pt(p[5])
        s.add_soft(And(2*ax==bx+cx, 2*ay==by+cy))
    else:
        ax, ay = pt(p[0])
        bx, by = pt(p[4])
        dx, dy = map(int, p[2].split(","))
        s.add_soft(And(ax==bx+dx, ay==by+dy))

s.check()
m=s.model()
print(f"{m[xs['X']]},{m[ys['X']]}")
