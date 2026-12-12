WITH SingleActionDays AS (
    SELECT
        user_id,
        action_date,
        MIN(action) AS action
    FROM activity
    GROUP BY
        user_id,
        action_date
    HAVING COUNT(*) = 1
),
StreakGroups AS (
    SELECT
        user_id,
        action,
        action_date,
        DATE_SUB(
            action_date,
            INTERVAL ROW_NUMBER() OVER (
                PARTITION BY user_id, action
                ORDER BY action_date ASC
            ) DAY
        ) AS grp_date
    FROM SingleActionDays
),
QualifiedStreaks AS (
    SELECT
        user_id,
        action,
        COUNT(*) AS streak_length,
        MIN(action_date) AS start_date,
        MAX(action_date) AS end_date,
        ROW_NUMBER() OVER (
            PARTITION BY user_id
            ORDER BY
                COUNT(*) DESC,
                action ASC,
                MIN(action_date) DESC
        ) AS rn
    FROM StreakGroups
    GROUP BY
        user_id,
        action,
        grp_date
    HAVING COUNT(*) >= 5
)
SELECT
    user_id,
    action,
    streak_length,
    start_date,
    end_date
FROM QualifiedStreaks
WHERE rn = 1
ORDER BY
    streak_length DESC,
    user_id ASC;