WITH DailyTotals AS (
    SELECT
        visited_on,
        SUM(amount) AS daily_amount
    FROM Customer
    GROUP BY visited_on
),
MovingWindow AS (
    SELECT
        visited_on,
        SUM(daily_amount) OVER (
            ORDER BY visited_on
            RANGE BETWEEN INTERVAL 6 DAY PRECEDING AND CURRENT ROW
        ) AS amount,
        ROUND(
            AVG(daily_amount) OVER (
                ORDER BY visited_on
                RANGE BETWEEN INTERVAL 6 DAY PRECEDING AND CURRENT ROW
            ),
            2
        ) AS average_amount,
        MIN(visited_on) OVER (
            ORDER BY visited_on
            RANGE BETWEEN INTERVAL 6 DAY PRECEDING AND CURRENT ROW
        ) AS window_start
    FROM DailyTotals
)
SELECT
    visited_on,
    amount,
    average_amount
FROM MovingWindow
WHERE DATEDIFF(visited_on, window_start) = 6
ORDER BY visited_on ASC;