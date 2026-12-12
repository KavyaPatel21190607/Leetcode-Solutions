SELECT
    sp.name
FROM SalesPerson AS sp
WHERE sp.sales_id NOT IN (
    SELECT DISTINCT
        o.sales_id
    FROM Orders AS o
    INNER JOIN Company AS c
        ON o.com_id = c.com_id
    WHERE c.name = 'RED'
);