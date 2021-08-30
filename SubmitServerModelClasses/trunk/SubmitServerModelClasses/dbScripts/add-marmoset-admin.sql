
-- --------------------------------------------------------

--
-- Add admin accounts for Marmoset to submitserver database
--

CREATE USER 'marmoset'@'%' IDENTIFIED BY 'marmosetpassword';
GRANT ALL PRIVILEGES ON submitserver.* TO 'marmoset'@'%' WITH GRANT OPTION;

INSERT INTO students VALUES(DEFAULT, 'd24lau', 'd24lau', 'David', 'Lau', 'yes', DEFAULT, DEFAULT, DEFAULT, 'd24lau');

ALTER USER 'marmoset'@'%' IDENTIFIED WITH mysql_native_password BY 'marmosetpassword';
flush privileges;
