CREATE TABLE t_menu (
    menu_id BIGINT PRIMARY KEY,
    menu_name VARCHAR(200) NOT NULL,
    menu_type INT NOT NULL,
    platform_flag TINYINT NOT NULL DEFAULT 0,
    parent_id BIGINT NOT NULL,
    sort INT,
    path VARCHAR(255),
    component VARCHAR(255),
    perms TEXT,
    perms_identifier TEXT,
    icon VARCHAR(100),
    context_menu_id BIGINT,
    frame_flag TINYINT NOT NULL DEFAULT 0,
    cache_flag TINYINT NOT NULL DEFAULT 0,
    visible_flag TINYINT NOT NULL DEFAULT 1,
    disabled_flag TINYINT NOT NULL DEFAULT 0,
    deleted_flag TINYINT NOT NULL DEFAULT 0,
    create_user_id BIGINT NOT NULL,
    create_time TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    update_user_id BIGINT,
    update_time TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT force_rollback_test CHECK (menu_name <> 'force-delete-failure' OR deleted_flag = 0)
);

CREATE TABLE t_role_menu (
    role_menu_id BIGINT PRIMARY KEY,
    role_id BIGINT NOT NULL,
    menu_id BIGINT NOT NULL,
    update_time TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    create_time TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE t_employee_menu (
    employee_menu_id BIGINT PRIMARY KEY,
    employee_id BIGINT NOT NULL,
    menu_id BIGINT NOT NULL,
    update_time TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    create_time TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
);
