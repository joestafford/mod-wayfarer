-- Explicit staging setup. Run separately from the content transaction.
CREATE TABLE IF NOT EXISTS `wayfarer_baseline` (
    `id` TINYINT UNSIGNED NOT NULL,
    `digest` CHAR(64) CHARACTER SET ascii COLLATE ascii_bin NOT NULL,
    PRIMARY KEY (`id`),
    CHECK (`id` = 1)
) ENGINE=InnoDB;
