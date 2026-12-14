-- =================================================================
-- TissDB Schema for Quanta Memora Project & SDD Templates
-- Compatible with TissQL (Quanta Tissu / TissDB)
-- =================================================================

DROP TABLE IF EXISTS templates;

CREATE TABLE IF NOT EXISTS templates (
    template_key TEXT NOT NULL UNIQUE,
    project_name TEXT NOT NULL,
    file_path TEXT NOT NULL,
    category TEXT NOT NULL,
    description TEXT,
    content TEXT NOT NULL
);

CREATE INDEX IF NOT EXISTS idx_templates_key ON templates(template_key);
CREATE INDEX IF NOT EXISTS idx_templates_project ON templates(project_name);
CREATE INDEX IF NOT EXISTS idx_templates_category ON templates(category);
