WITH RECURSIVE SplitWords AS (
    SELECT
        content_id,
        content_text AS original_text,
        1 AS word_idx,
        CASE
            WHEN INSTR(content_text, ' ') > 0
                THEN SUBSTRING(content_text, 1, INSTR(content_text, ' ') - 1)
            ELSE content_text
        END AS word,
        CASE
            WHEN INSTR(content_text, ' ') > 0
                THEN SUBSTRING(content_text, INSTR(content_text, ' ') + 1)
            ELSE ''
        END AS rest
    FROM user_content

    UNION ALL

    SELECT
        content_id,
        original_text,
        word_idx + 1,
        CASE
            WHEN INSTR(rest, ' ') > 0
                THEN SUBSTRING(rest, 1, INSTR(rest, ' ') - 1)
            ELSE rest
        END AS word,
        CASE
            WHEN INSTR(rest, ' ') > 0
                THEN SUBSTRING(rest, INSTR(rest, ' ') + 1)
            ELSE ''
        END AS rest
    FROM SplitWords
    WHERE rest <> ''
),
FormattedWords AS (
    SELECT
        content_id,
        original_text,
        word_idx,
        CASE
            -- Rule 1: Word starts with a character that is NOT an English letter -> leave unchanged
            WHEN word NOT REGEXP '^[A-Za-z]' THEN word

            -- Rule 2: Word consists of 2+ non-empty parts of English letters joined by '-'
            WHEN word REGEXP '^[A-Za-z]+(-[A-Za-z]+)+$' THEN (
                WITH RECURSIVE Parts AS (
                    SELECT
                        1 AS p_idx,
                        CASE
                            WHEN INSTR(word, '-') > 0
                                THEN SUBSTRING(word, 1, INSTR(word, '-') - 1)
                            ELSE word
                        END AS part,
                        CASE
                            WHEN INSTR(word, '-') > 0
                                THEN SUBSTRING(word, INSTR(word, '-') + 1)
                            ELSE ''
                        END AS p_rest

                    UNION ALL

                    SELECT
                        p_idx + 1,
                        CASE
                            WHEN INSTR(p_rest, '-') > 0
                                THEN SUBSTRING(p_rest, 1, INSTR(p_rest, '-') - 1)
                            ELSE p_rest
                        END AS part,
                        CASE
                            WHEN INSTR(p_rest, '-') > 0
                                THEN SUBSTRING(p_rest, INSTR(p_rest, '-') + 1)
                            ELSE ''
                        END AS p_rest
                    FROM Parts
                    WHERE p_rest <> ''
                )
                SELECT GROUP_CONCAT(
                    CONCAT(UPPER(LEFT(part, 1)), LOWER(SUBSTRING(part, 2)))
                    ORDER BY p_idx SEPARATOR '-'
                )
                FROM Parts
            )

            -- Rule 3: Otherwise, first char uppercase and remaining English letters lowercase
            ELSE CONCAT(
                UPPER(LEFT(word, 1)),
                LOWER(SUBSTRING(word, 2))
            )
        END AS formatted_word
    FROM SplitWords
)
SELECT
    content_id,
    original_text,
    GROUP_CONCAT(formatted_word ORDER BY word_idx SEPARATOR ' ') AS converted_text
FROM FormattedWords
GROUP BY content_id, original_text
ORDER BY content_id ASC;