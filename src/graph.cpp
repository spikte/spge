#include "../include/graph.hpp"

bool GraphListEdge::operator==(const GraphListEdge& other) const {
    return (src == other.src && dst == other.dst) || (src == other.dst && dst == other.src);
}
