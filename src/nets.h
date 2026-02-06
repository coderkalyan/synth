#ifndef ATHENA_NETS_H
#define ATHENA_NETS_H

#include "ints.h"

namespace athena {
/**
 * A data object is a a representation of a net or variable.
 */
struct DataObject {
    /**
     * Represents the different net types in SystemVerilog.
     */
    enum class NetType : u8 {
        /**
         * A net with a single active driver. This corresponds to the `wire`
         * net type in syntax. While this supports multiple drivers (gates or
         * continuous assignments), conflicts will cause an `x` value.
         *
         * The `tri` net type is a synonym for `wire` and should be lowered
         * as such.
         *
         * LRM 2017 6.6.1:
         * The wire and tri nets connect elements. The net types wire and tri
         * shall be identical in their syntax and functions; two names are
         * provided so that the name of a net can indicate the purpose of the
         * net in that model. A wire net can be used for nets that are driven by
         * a single gate or continuous assignment. The tri net type can be used
         * where multiple drivers drive a net.
         * Logical conflicts from multiple sources of the same strength on a
         * wire or a tri net result in x (unknown) values.
         */
        Wire,

        /**
         * A net enforced with at most one driver. This corresponds to the
         * `uwire` type in syntax.
         *
         * LRM 2017 6.6.2:
         * The uwire net is an unresolved or unidriver wire and is used to model
         * nets that allow only a single driver. The uwire type can be used to
         * enforce this restriction. It shall be an error to connect any bit of
         * a uwire net to more than one driver. It shall be an error to connect
         * a uwire net to a bidirectional terminal of a bidirectional pass
         * switch.
         * The port connection rule in 23.3.3.6 enforces this restriction across
         * the net hierarchy or shall issue a warning if not.
         */
        WireUnresolved,

        /**
         * A wire with multiple drivers that resolves conflicts via a reduction
         * and. See LRM 2017 Table 6-3.
         *
         * This corresponds to the identical `wand` and `triand` wires in
         * syntax.
         */
        WireAnd,

        /**
         * A wire with multiple drivers that resolves conflicts via a reduction
         * or. See LRM 2017 Table 6-4.
         *
         * This corresponds to the identical `wor` and `trior` wires in syntax.
         */
        WireOr,

        // TODO: Add trireg (LRM 2017 6.6.4)

        /**
         * A net with a resistive pull-down device. This corresponds to the
         * `tri0` net in syntax. See LRM 2017 Table 6-5.
         */
        PullDown,

        /**
         * A net with a resistive pull-up device. This corresponds to the
         * `tri1` net in syntax. See LRM 2017 Table 6-5.
         */
        PullUp,

        // TODO: Add supply nets (LRM 2017 6.6.6)
        // TODO: Add user defined net types (LRM 2017 6.6.7)
    };

    /**
     * Drive strengths.
     */
    enum class DriveStrength : u8 {
        Supply,
        Strong,
        Pull,
        Weak,
    };

    /**
     * Charge strengths.
     */
    enum class ChargeStrength : u8 {
        Small,
        Medium,
        Large,
    };

    // TODO: actually store these values at runtime as needed, some may
    //  not need to be stored explicitly
};
}; /* namespace athena */

#endif /* ATHENA_NETS_H */
