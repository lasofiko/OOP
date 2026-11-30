#include "criterion.h"

len_criterion::len_criterion(double max_len) : max_len_(max_len)
{
}
bool len_criterion:: matches(const route& r) const 
{
    return r.getLength()<max_len_;
}
bool all_criterion::matches(const route&) const
{
    return true;
}