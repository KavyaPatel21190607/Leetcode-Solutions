WITH ParsedIPs AS (
    SELECT
        ip,
        (CHAR_LENGTH(ip) - CHAR_LENGTH(REPLACE(ip, '.', '')) + 1) AS octet_count,
        SUBSTRING_INDEX(ip, '.', 1) AS o1,
        SUBSTRING_INDEX(SUBSTRING_INDEX(ip, '.', 2), '.', -1) AS o2,
        SUBSTRING_INDEX(SUBSTRING_INDEX(ip, '.', 3), '.', -1) AS o3,
        SUBSTRING_INDEX(SUBSTRING_INDEX(ip, '.', 4), '.', -1) AS o4
    FROM logs
),
InvalidFlags AS (
    SELECT
        ip,
        CASE
            WHEN octet_count <> 4 THEN 1
            WHEN o1 NOT REGEXP '^(0|[1-9][0-9]{0,2})$'
              OR o2 NOT REGEXP '^(0|[1-9][0-9]{0,2})$'
              OR o3 NOT REGEXP '^(0|[1-9][0-9]{0,2})$'
              OR o4 NOT REGEXP '^(0|[1-9][0-9]{0,2})$' THEN 1
            WHEN CAST(o1 AS UNSIGNED) > 255
              OR CAST(o2 AS UNSIGNED) > 255
              OR CAST(o3 AS UNSIGNED) > 255
              OR CAST(o4 AS UNSIGNED) > 255 THEN 1
            ELSE 0
        END AS is_invalid
    FROM ParsedIPs
)
SELECT
    ip,
    COUNT(*) AS invalid_count
FROM InvalidFlags
WHERE is_invalid = 1
GROUP BY ip
ORDER BY
    invalid_count DESC,
    ip DESC;