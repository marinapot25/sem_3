template<typename ForwardIterator, typename UnaryPredicate>
ForwardIterator max_element_if(ForwardIterator first, ForwardIterator last, UnaryPredicate pred)
{
    ForwardIterator max = last;
    for(auto it = first; it != last; ++it) {
        if(pred(*it)) {
            if(max == last || *max < *it) {
                max = it;
            }
        }
    }
    return max;
}