Round-based Verilog of BAKSHEESH: `baksheesh.v` (unprotected) and `baksheesh_ti.v` (3-share threshold implementation, the key shared as well). Bit i of a port is bit i of the specification.
Check with Icarus Verilog, in this directory: `iverilog -o tb tb.v baksheesh.v && vvp -n tb` and `iverilog -o tb_ti tb_ti.v baksheesh_ti.v && vvp -n tb_ti`.
