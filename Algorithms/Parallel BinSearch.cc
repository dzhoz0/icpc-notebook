check[i]: list of condition have mid = i

loop log_Q times:
    reset Data Struct
    reset Check Array

    loop every i that l[i] < r[i]:
        mid = (l[i] + r[i]) / 2
        push i into check[mid]

    loop through updates q:
        update q to Data Struct
        loop every i inside check[q]:
            if condition i is satisfied:
                r[i] = q
            else:
                l[i] = q + 1
