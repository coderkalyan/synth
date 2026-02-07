module single_line (
    input  logic [3:0] a,
    input  logic [3:0] b,
    output logic [3:0] out
);
    // Expected logic: out = a + b;
    always_comb out = a + b;
endmodule

module blocking_chain (
    input  logic [3:0] a,
    input  logic [3:0] b,
    output logic [3:0] out
);
    // Expected logic: out = (a + b) + a
    always_comb begin
        out = a;
        out = out + b;
        out = out + a;
    end
endmodule

module nested_priority (
    input  logic [1:0] sel,
    input  logic [7:0] d0, d1, d2,
    output logic [7:0] z
);
    // Expected: z = sel[1] ? d2 : (sel[0] ? d1 : d0);
    always_comb begin
        z = d0;
        if (sel[0]) begin
            z = d1;
        end
        if (sel[1]) begin
            z = d2;
        end
    end
endmodule

module case_overlap (
    input  logic [1:0] code,
    input  logic [3:0] val_in,
    output logic [3:0] val_out
);
    // Expected: val_out = (code == 2'b10) ? 4'b0000 : 
    //                    ((code == 2'b01) ? ~val_in : val_in);
    always_comb begin
        val_out = val_in;
        case (code)
            2'b01: val_out = ~val_in;
            2'b10: val_out = 4'b0000;
            default: val_out = val_in;
        endcase
    end
endmodule
