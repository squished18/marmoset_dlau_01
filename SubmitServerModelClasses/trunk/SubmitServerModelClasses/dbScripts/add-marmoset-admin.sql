
-- --------------------------------------------------------

--
-- Add admin account for Marmoset to submitserver database
--

CREATE USER 'marmoset'@'%' IDENTIFIED BY 'marmosetpassword';
GRANT ALL PRIVILEGES ON submitserver.* TO 'marmoset'@'%' WITH GRANT OPTION;
