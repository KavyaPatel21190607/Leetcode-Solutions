WITH HighTrafficRows AS (
    SELECT
        id,
        visit_date,
        people,
        id - ROW_NUMBER() OVER (ORDER BY id ASC) AS grp
    FROM Stadium
    WHERE people >= 100
),
ValidGroups AS (
    SELECT
        grp
    FROM HighTrafficRows
    GROUP BY grp
    HAVING COUNT(*) >= 3
)
SELECT
    ht.id,
    ht.visit_date,
    ht.people
FROM HighTrafficRows AS ht
INNER JOIN ValidGroups AS vg
    ON ht.grp = vg.grp
ORDER BY ht.visit_date ASC;