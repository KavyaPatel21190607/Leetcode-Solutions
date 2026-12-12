WITH RECURSIVE Hierarchy AS (
    SELECT
        employee_id,
        employee_name,
        manager_id,
        salary,
        1 AS level,
        employee_id AS root_id
    FROM Employees
    WHERE manager_id IS NULL

    UNION ALL

    SELECT
        e.employee_id,
        e.employee_name,
        e.manager_id,
        e.salary,
        h.level + 1 AS level,
        h.root_id
    FROM Employees AS e
    INNER JOIN Hierarchy AS h
        ON e.manager_id = h.employee_id
),
SubtreePairs AS (
    -- Every ancestor-descendant (or self) relationship in the tree
    SELECT
        e1.employee_id AS manager_emp_id,
        e2.employee_id AS report_emp_id,
        e2.salary AS report_salary
    FROM Employees AS e1
    INNER JOIN Employees AS e2
        ON e2.employee_id = e1.employee_id

    UNION ALL

    SELECT
        sp.manager_emp_id,
        e.employee_id AS report_emp_id,
        e.salary AS report_salary
    FROM SubtreePairs AS sp
    INNER JOIN Employees AS e
        ON e.manager_id = sp.report_emp_id
),
Rollups AS (
    SELECT
        manager_emp_id AS employee_id,
        COUNT(*) - 1 AS team_size,
        SUM(report_salary) AS budget
    FROM SubtreePairs
    GROUP BY manager_emp_id
)
SELECT
    h.employee_id,
    h.employee_name,
    h.level,
    r.team_size,
    r.budget
FROM Hierarchy AS h
INNER JOIN Rollups AS r
    ON h.employee_id = r.employee_id
ORDER BY
    h.level ASC,
    r.budget DESC,
    h.employee_name ASC;