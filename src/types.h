#ifndef ATHENA_TYPES_H
#define ATHENA_TYPES_H

#include "ints.h"

namespace athena {
/**
 * Unpacked representation of a SystemVerilog datatype. Types can
 * reference other types as Type::Ref (these references need to be unpacked
 * separately), so these technically form a node in the "forest" of types.
 */
struct Type {
    /**
     * Opaque handle to an interned type that can be unpacked into
     * an instance of the Type struct.
     */
    enum class Ref : u32 {};

    /**
     * Represents the different kinds of types in SystemVerilog. Types are
     * syntactic only and alias to underlying types (reg, integer, etc) are not
     * recorded here and should be translated before storage.
     *
     * These aliases are:
     * reg      -> logic
     * shortint -> bit signed   [15:0]
     * int      -> bit signed   [31:0]
     * longint  -> bit signed   [63:0]
     * byte     -> bit signed   [ 7:0]
     * integer  -> logic signed [31:0]
     * time     -> logic        [63:0]
     * realtime -> real
     *
     * TODO: Check if time actually supports all the underlying operations or
     * needs to be separate.
     */
    enum class ValueKind : u8 {
        /**
         * Nonexistant data. SystemVerilog does not have full suppoort for an
         * algebraic unit type, but void can be used for both function returns
         * and tagged union members.
         */
        Void,

        /**
         * 4 state scalar primitive storing a single binary digit of 0, 1, x, z.
         */
        Logic,

        /**
         * 2 state scalar primitive storing a single binary digit of 0, 1.
         */
        Bit,

        /**
         * Packed array (also known as a vector in some contexts). Contains an
         * element type and compile time known lower and upper bounds.
         */
        PackedArray,

        /**
         * Unpacked array. Contains an element type and compile time known
         * lower and upper bounds.
         */
        UnpackedArray,

        /**
         * Unpacked array with runtime known size. Contains an element type.
         */
        DynamicArray,

        /**
         * 32 bit float data type.
         */
        ShortReal,

        /**
         * 64 bit float data type.
         */
        Real,

        /**
         * Storage for pointers passed using the DPI.
         */
        CHandle,

        /**
         * Class type. Variables of this type store a handle to a class object.
         */
        Class,

        /**
         * Ordered collection of characters. The element type is a byte (i.e.
         * 8-bit signed 2-state bit). The length of strings is dynamic and
         * stored at runtime.
         */
        String,

        /**
         * Used to synchronize and/or communicate between concurrently active
         * processes.
         */
        Event,

        /**
         * Enumerated list of integral named constants. Enum types are backed
         * by an explicit integral data type that they wrap. In the case that
         * the type is not declared in the syntax, it is assumed by the spec to
         * be `int` and must be instantiated as such.
         */
        Enum,
    };

    /**
     * Opaque type data (payload). The active field is defined by `kind`. For
     * memory locality, the payload is fixed at 32 bits - types that require
     * more storage use this as an opaque index.
     */
    union Payload {
        /**
         * Empty payload, if no extra data needed for type.
         */
        using Unused = u32;

        /**
         * Scalar type information.
         */
        struct Scalar {
            /**
             * Signedness.
             */
            const bool is_signed;
        };

        /**
         * PackedArray and UnpackedArray type information. Arrays store an
         * element type and range (start and end) of bits. The length is defined
         * as end - start + 1, as the end is inclusive.
         *
         * LRM 2017 7.4.1:
         * The maximum size of a packed array can be limited, but shall be at
         * least 65'536 (2^16) bits.
         *
         * LRM 2017 7.4.2:
         * Implementations may limit the maximum size of an array, but they
         * shall allow at least 16'777'216 (2^24) elements.
         */
        struct FixedArray {
            const Ref element_type;
            const struct {
                u32 start;
                u32 end;
            } range;

            constexpr u32 size() {
                return range.end - range.start + 1;
            }

            static constexpr u32 size_max_packed   = 65'536;
            static constexpr u32 size_max_unpacked = 16'777'216;
        };

        /**
         * DynamicArray type information. This only stores the element
         * type, as the length is defined at runtime.
         */
        struct DynamicArray {
            const Ref element_type;
        };

        const Unused       unused = 0;
        const Scalar       scalar;
        const FixedArray   fixed_array;
        const DynamicArray dynamic_array;
    };

    /**
     * Kind of type (tag).
     */
    const ValueKind kind;
    const Payload   payload;
};
}; /* namespace athena */

#endif /* ATHENA_TYPES_H */
