-- Export on the 8.3 stable ROM, resume on the candidate ROM.
local here = (debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local export = os.getenv("PW_LEGACY_WORLD")=="export"
require("frontier_facility")(os.getenv("PW_CASE_NAME") or "DomeLegacyWorld", {{
  name="legacy_world", fac="dome", mode="rest", worldExport=export, worldResume=not export,
}})
