`timescale 1ns/1ps
// Runs ../reference/testcases.md (one table row per test case).
module tb;
  reg clk = 0, start = 0; reg [127:0] pt, key, want; wire [127:0] ct; wire done;
  integer f, n = 0, pass = 0, cyc, got, idx; reg [8*400-1:0] line;
  baksheesh dut(.clk(clk), .start(start), .pt(pt), .key(key), .ct(ct), .done(done));
  always #5 clk = ~clk;
  initial begin
    f = $fopen("../reference/testcases.md", "r");
    if (f == 0) begin $display("cannot open ../reference/testcases.md"); $finish; end
    while ($fgets(line, f)) begin
      got = $sscanf(line, "| %d | %h | %h | %h |", idx, key, pt, want);
      if (got == 4) begin
        @(negedge clk) start = 1; @(negedge clk) start = 0; cyc = 1;
        while (done !== 1'b1 && cyc < 100) begin @(negedge clk); cyc = cyc + 1; end
        n = n + 1;
        if (ct === want) begin pass = pass + 1; $display("test case %0d: pass", n); end
        else $display("test case %0d: FAIL (got %h)", n, ct);
      end
    end
    $display("passed %0d / %0d", pass, n); $finish;
  end
endmodule
