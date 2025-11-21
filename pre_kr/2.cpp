template<typename Iterator, typename Function>
void transform_inplace(Iterator first, Iterator last, Function func)
{
    for(Iterator it = first; it != last; ++it)
    {
        func(*it);
    }
}