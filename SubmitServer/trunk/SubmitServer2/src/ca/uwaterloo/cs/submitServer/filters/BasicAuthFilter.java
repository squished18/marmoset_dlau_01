package ca.uwaterloo.cs.submitServer.filters;

import java.io.IOException;
import java.io.UnsupportedEncodingException;

import java.util.Base64;

import javax.servlet.FilterChain;

import javax.servlet.ServletException;
import javax.servlet.ServletRequest;
import javax.servlet.ServletResponse;

import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;

import java.sql.Connection;
import java.sql.SQLException;

import edu.umd.cs.marmoset.modelClasses.Student;

import edu.umd.cs.submitServer.filters.SubmitServerFilter;

import ca.uwaterloo.cs.submitServer.DummyAuthWrapper;

/*
 * This filter allows the server to request student authentication via
 * HTTP Basic Auth and to check passwords against the database as an
 * alternative to a more complicated external authentication system.
 *
 * @author jtparkin
 *
 */

public class BasicAuthFilter extends SubmitServerFilter {

  public void doFilter(ServletRequest req, ServletResponse resp, FilterChain chain)
    throws ServletException, IOException
  {
    HttpServletResponse response = (HttpServletResponse) resp;
    HttpServletRequest  request  = (HttpServletRequest)  req;

    /* Don't require authentication for bulildServer requests */
    if (request.getRequestURI().contains("buildServer")) {
      chain.doFilter(request, response);
      return;
    }

    String auth_header = request.getHeader("Authorization");
    if (auth_header != null) {
      String[] credentials = decodeAuthHeader(auth_header);

      String     pass = null;
      Connection conn = null;

      try {
        conn = getConnection();

        Student student = Student.lookupByCampusUID(credentials[0], conn);
        if (student != null)
          pass = student.getPassword();
      } catch (SQLException e) {
        handleSQLException(e);
        throw new ServletException(e);
      } finally {
        releaseConnection(conn);
      }

      if (pass != null && credentials[1].equals(pass)) {
        DummyAuthWrapper auth_request = new DummyAuthWrapper(request);
        auth_request.setRemoteUser(credentials[0]);

        chain.doFilter(auth_request, response);
        return;
      }
    }

    /* Send HTTP401 with WWW-Authenticate header so that browser
     * will authenticate.
     */
    response.setStatus(HttpServletResponse.SC_UNAUTHORIZED);
    response.setHeader("WWW-Authenticate",
                       "BASIC realm=\"Marmoset Testing\"");
    chain.doFilter(request, response);
  }

  private String[] decodeAuthHeader(String header)
    throws ServletException
  {
    /*
     * The format of the header is simply:
     * "Basic (base64)user:password"
     *
     * So we need to split on " ", decode the second token as
     * base64 and then split the result on ":".
     *
     */
    byte[] decoded_bytes = Base64.getDecoder().decode(header.split(" ")[1]);
    try {
      String decoded = new String(decoded_bytes, "UTF-8");
      return decoded.split(":");
    } catch(UnsupportedEncodingException e) {
      /*
       * This should never happen, I don't know of any modern
       * software that doesn't support UTF-8.
       */
      throw new ServletException("No UTF-8 support!");
    }
  }

}


