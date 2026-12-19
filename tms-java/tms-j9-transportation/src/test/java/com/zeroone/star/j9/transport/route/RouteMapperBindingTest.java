package com.zeroone.star.j9.transport.route;

import com.zeroone.star.project.query.j9.route.RouteNameQuery;
import org.apache.ibatis.builder.xml.XMLMapperBuilder;
import org.apache.ibatis.io.Resources;
import org.apache.ibatis.mapping.BoundSql;
import org.apache.ibatis.mapping.MappedStatement;
import org.apache.ibatis.session.Configuration;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.io.InputStream;
import java.util.HashMap;
import java.util.Map;

import static org.assertj.core.api.Assertions.assertThat;

/** 临时验证：route 模块 XML 可解析、语句可绑定、参数映射非空。 */
class RouteMapperBindingTest {

    private Configuration configuration;

    @BeforeEach
    void setUp() throws Exception {
        configuration = new Configuration();
        String resource = "mapper/route/RouteMapper.xml";
        try (InputStream input = Resources.getResourceAsStream(resource)) {
            new XMLMapperBuilder(input, configuration, resource, configuration.getSqlFragments()).parse();
        }
    }

    @Test
    void everyRouteMapperStatementBindsWithParameters() {
        String ns = RouteMapper.class.getName();
        for (var method : RouteMapper.class.getDeclaredMethods()) {
            String id = ns + "." + method.getName();
            assertThat(configuration.hasStatement(id)).as(id).isTrue();
            MappedStatement statement = configuration.getMappedStatement(id);
            Map<String, Object> params = new HashMap<>();
            params.put("enterpriseId", 7L);
            params.put("routeType", 1002998L);
            params.put("routeId", 1L);
            params.put("q", new com.zeroone.star.project.query.j9.route.RoutePageQuery());
            params.put("paths", java.util.List.of(new com.zeroone.star.j9.transport.route.entity.TransportRoutePathDO()));
            BoundSql bound = statement.getBoundSql(params);
            assertThat(bound.getSql()).as(id).doesNotContain("${");
            assertThat(bound.getParameterMappings()).as(id).isNotEmpty();
        }
    }

    @Test
    void nameListQueryForcesEnterpriseAndEnabledFilter() {
        MappedStatement statement = configuration.getMappedStatement(RouteMapper.class.getName() + ".selectRouteNameList");
        String sql = statement.getBoundSql(new HashMap<>()).getSql();
        assertThat(sql).contains("enterprise_id", "deleted_flag = 0", "disabled_flag = 0");
    }
}
