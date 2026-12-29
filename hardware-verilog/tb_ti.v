`timescale 1ns/1ps
// Runs ../reference/testcases.md, each case NM times with new random masks.
module tb_ti;
  parameter NM = 4;
  reg clk = 0, reset_n = 0, start = 0; reg [127:0] pt, key, want, m1, m2, km1, km2; wire [127:0] ct; wire ready;
  integer f, n = 0, runs = 0, pass = 0, ok, cyc, got, idx, j, seen, seed = 7; reg [127:0] o; reg [8*400-1:0] line;
  baksheesh_ti dut(reset_n, clk, pt, key, m1, m2, start, ct, ready, km1, km2);
  always #5 clk = ~clk;
  always @(posedge clk) if (ready === 1'b1) begin o = ct; seen = 1; end
  function [127:0] rnd128; input dummy; rnd128 = {$random(seed), $random(seed), $random(seed), $random(seed)}; endfunction
  initial begin
    f = $fopen("../reference/testcases.md", "r");
    if (f == 0) begin $display("cannot open ../reference/testcases.md"); $finish; end
    @(negedge clk); @(negedge clk) reset_n = 1;
    while ($fgets(line, f)) begin
      got = $sscanf(line, "| %d | %h | %h | %h |", idx, key, pt, want);
      if (got == 4) begin
        n = n + 1; ok = 0;
        for (j = 0; j < NM; j = j + 1) begin
          m1 = rnd128(0); m2 = rnd128(0); km1 = rnd128(0); km2 = rnd128(0); seen = 0;
          @(negedge clk) start = 1; @(negedge clk) start = 0; cyc = 1;
          while (!seen && cyc < 100) begin @(negedge clk); cyc = cyc + 1; end
          repeat (3) @(negedge clk);
          runs = runs + 1;
          if (seen && o === want) ok = ok + 1; else $display("test case %0d, masking %0d: FAIL (got %h)", n, j, o);
        end
        pass = pass + ok;
        if (ok == NM) $display("test case %0d: pass (%0d maskings)", n, NM);
      end
    end
    $display("passed %0d / %0d", pass, runs); $finish;
  end
endmodule
