-- Explicit schema setup for the experimental, cache-only shield offers.
CREATE TABLE IF NOT EXISTS `wayfarer_shield_offer` (
    `item` INT UNSIGNED NOT NULL,
    `slot` SMALLINT UNSIGNED NOT NULL,
    `active` BOOLEAN NOT NULL,
    PRIMARY KEY (`item`),
    UNIQUE KEY (`slot`)
) ENGINE=InnoDB;
